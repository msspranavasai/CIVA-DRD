#include "ompt_util.hpp"
#include "ompt_globals.hpp"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __APPLE__
#include <dlfcn.h>
#include <mach-o/loader.h>
#include <pthread.h>
#include <atomic>
#include <mutex>
#include <string>
#include <unordered_map>

static std::atomic<int> next_tid{0};
static thread_local int tl_tid = -1;
static std::mutex sym_mtx;
static std::unordered_map<uint64_t, int> *line_cache = nullptr;

void init_dwfl() {
    // On macOS, line resolution uses dladdr + llvm-symbolizer with in-memory address caching.
}

static uintptr_t get_macho_text_vmaddr(const void *fbase) {
    if (!fbase) return 0x100000000ULL;
    const struct mach_header_64 *hdr = (const struct mach_header_64 *)fbase;
    if (hdr->magic != MH_MAGIC_64) return 0x100000000ULL;
    const struct load_command *lc = (const struct load_command *)(hdr + 1);
    for (uint32_t i = 0; i < hdr->ncmds; i++) {
        if (lc->cmd == LC_SEGMENT_64) {
            const struct segment_command_64 *seg = (const struct segment_command_64 *)lc;
            if (strcmp(seg->segname, "__TEXT") == 0) {
                return (uintptr_t)seg->vmaddr;
            }
        }
        lc = (const struct load_command *)((const char *)lc + lc->cmdsize);
    }
    return 0x100000000ULL;
}

int resolve_line_info(const void *codeptr_ra, bool use_decl) {
    if (!codeptr_ra) return -1;
    std::lock_guard<std::mutex> lock(sym_mtx);
    if (!line_cache) {
        line_cache = new std::unordered_map<uint64_t, int>();
    }
    uint64_t cache_key = (((uint64_t)(uintptr_t)codeptr_ra) << 1) | (use_decl ? 1ULL : 0ULL);
    auto it = line_cache->find(cache_key);
    if (it != line_cache->end()) {
        return it->second;
    }

    uintptr_t raw_addr = (uintptr_t)codeptr_ra;
    uintptr_t query_addr = use_decl ? raw_addr : (raw_addr > 0 ? raw_addr - 1 : raw_addr);

    Dl_info info;
    if (!dladdr((const void *)query_addr, &info) || !info.dli_fname || !info.dli_fbase) {
        return -1;
    }

    uintptr_t text_vmaddr = get_macho_text_vmaddr(info.dli_fbase);
    uintptr_t file_addr = query_addr - (uintptr_t)info.dli_fbase + text_vmaddr;

    const char *symbolizer = "/opt/homebrew/opt/llvm/bin/llvm-symbolizer";
    if (access(symbolizer, X_OK) != 0) {
        symbolizer = "llvm-symbolizer";
    }

    char cmd[2048];
    snprintf(
        cmd,
        sizeof(cmd),
        "%s --output-style=JSON -f -e \"%s\" 0x%lx 2>/dev/null",
        symbolizer,
        info.dli_fname,
        (unsigned long)file_addr
    );

    FILE *fp = popen(cmd, "r");
    int resolved_line = -1;
    if (fp) {
        char buf[4096];
        std::string out;
        while (fgets(buf, sizeof(buf), fp)) {
            out += buf;
        }
        pclose(fp);

        auto extract_json_int = [&](const char *key) -> int {
            const char *pos = strstr(out.c_str(), key);
            if (!pos) return -1;
            pos += strlen(key);
            while (*pos && (*pos == ':' || *pos == ' ')) pos++;
            int val = atoi(pos);
            return val > 0 ? val : -1;
        };

        if (use_decl) {
            resolved_line = extract_json_int("\"FunctionStartLine\"");
            if (resolved_line <= 0) {
                resolved_line = extract_json_int("\"Line\"");
            }
        } else {
            resolved_line = extract_json_int("\"Line\"");
        }
    }

    if (resolved_line <= 0 && use_decl) {
        // Fallback: try query_addr + 4 in case prologue nop precedes debug entry
        snprintf(
            cmd,
            sizeof(cmd),
            "%s --output-style=JSON -f -e \"%s\" 0x%lx 2>/dev/null",
            symbolizer,
            info.dli_fname,
            (unsigned long)(file_addr + 4)
        );
        FILE *fp2 = popen(cmd, "r");
        if (fp2) {
            char buf[4096];
            std::string out;
            while (fgets(buf, sizeof(buf), fp2)) {
                out += buf;
            }
            pclose(fp2);
            const char *pos = strstr(out.c_str(), "\"FunctionStartLine\"");
            if (pos) {
                pos += strlen("\"FunctionStartLine\"");
                while (*pos && (*pos == ':' || *pos == ' ')) pos++;
                int val = atoi(pos);
                if (val > 0) resolved_line = val;
            }
            if (resolved_line <= 0) {
                pos = strstr(out.c_str(), "\"Line\"");
                if (pos) {
                    pos += strlen("\"Line\"");
                    while (*pos && (*pos == ':' || *pos == ' ')) pos++;
                    int val = atoi(pos);
                    if (val > 0) resolved_line = val;
                }
            }
        }
    }

    (*line_cache)[cache_key] = resolved_line;
    return resolved_line;
}

int get_current_thread_id() {
    if (get_thread_data) {
        ompt_data_t *td = get_thread_data();
        if (td) {
            if (td->value == 0 && tl_tid == -1) {
                tl_tid = next_tid.fetch_add(1);
                td->value = (uint64_t)(tl_tid + 1);
            }
            if (td->value > 0) {
                return (int)(td->value - 1);
            }
        }
    }
    if (tl_tid == -1) {
        tl_tid = next_tid.fetch_add(1);
    }
    return tl_tid;
}

#else
#include <elfutils/libdwfl.h>
#include <dwarf.h>
#include <sys/syscall.h>

void init_dwfl() {
    static const Dwfl_Callbacks callbacks = {
        .find_elf = dwfl_linux_proc_find_elf,
        .find_debuginfo = dwfl_standard_find_debuginfo,
        .section_address = dwfl_offline_section_address
    };

    dwfl = dwfl_begin(&callbacks);
    if (!dwfl) {
        fprintf(stderr, "dwfl_begin failed\n");
        return;
    }

    if (dwfl_linux_proc_report(dwfl, getpid()) != 0) {
        fprintf(stderr, "dwfl_linux_proc_report failed\n");
        dwfl_end(dwfl);
        dwfl = nullptr;
        return;
    }

    if (dwfl_report_end(dwfl, NULL, NULL) != 0) {
        fprintf(stderr, "dwfl_report_end failed\n");
        dwfl_end(dwfl);
        dwfl = nullptr;
    }
}

int resolve_line_info(const void *codeptr_ra, bool use_decl) {
    if (!dwfl || !codeptr_ra) return -1;

    Dwarf_Addr addr = (Dwarf_Addr)codeptr_ra;
    Dwfl_Module *mod = dwfl_addrmodule(dwfl, addr);
    if (!mod) return -1;

    if (use_decl) {
        Dwarf_Addr bias = 0;
        Dwarf_Die die;
        if (dwfl_module_addrdie(mod, addr, &bias)) {
            Dwarf_Die *scopes = NULL;
            int nscopes = dwarf_getscopes(dwfl_module_addrdie(mod, addr, &bias), addr - bias, &scopes);
            for (int i = 0; i < nscopes; i++) {
                if (dwarf_tag(&scopes[i]) == DW_TAG_subprogram) {
                    int decl_line = -1;
                    if (dwarf_decl_line(&scopes[i], &decl_line) == 0 && decl_line > 0) {
                        free(scopes);
                        return decl_line;
                    }
                }
            }
            free(scopes);
        }
    }

    Dwfl_Line *line = dwfl_module_getsrc(mod, addr);
    if (!line) {
        line = dwfl_module_getsrc(mod, addr - 1);
        if (!line) return -1;
    }

    int lineno;
    const char *filename = dwfl_lineinfo(line, &addr, &lineno, NULL, NULL, NULL);
    if (filename) return lineno;
    return -1;
}

int get_current_thread_id() {
    static int base_tid = -1;
    int sys_tid = (int)syscall(SYS_gettid);
    if (base_tid == -1) base_tid = sys_tid;
    return sys_tid - base_tid;
}
#endif

