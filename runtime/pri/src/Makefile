UNAME_S := $(shell uname -s)
ifneq ($(wildcard /opt/homebrew/opt/llvm/bin/clang++),)
    CXX := /opt/homebrew/opt/llvm/bin/clang++
else
    CXX ?= c++
endif
CXXFLAGS ?= -std=c++17 -O2 -fPIC -Wno-deprecated-declarations

ifeq ($(UNAME_S),Darwin)
    OMP_LIB := /opt/homebrew/opt/llvm/lib
    LDFLAGS_SHARED = -ldl -L$(OMP_LIB) -lomp -Wl,-rpath,$(OMP_LIB) -Wl,-install_name,@rpath/pri.so -Wl,-undefined,dynamic_lookup
else
    LDFLAGS_SHARED = -ldw -lelf -ltbb -ldl
endif

SRCS = ompt_init.cpp ompt_callbacks.cpp ompt_util.cpp ompt_globals.cpp pthread_wrappers.cpp

buildLibrary: $(SRCS) ompt_callbacks.hpp ompt_globals.hpp ompt_util.hpp
	mkdir -p ../build
	$(CXX) -shared $(CXXFLAGS) $(SRCS) -o ../build/pri.so $(LDFLAGS_SHARED)

clean:
	rm -rf ../build
