#ifndef OMPT_UTIL_H
#define OMPT_UTIL_H

void init_dwfl();
int resolve_line_info(const void *codeptr_ra, bool use_decl = false);
int get_current_thread_id();

#endif

