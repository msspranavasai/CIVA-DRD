UNAME_S := $(shell uname -s)
ifneq ($(wildcard /opt/homebrew/opt/llvm/bin/clang++),)
    CXX := /opt/homebrew/opt/llvm/bin/clang++
else
    CXX ?= c++
endif
CXXFLAGS ?= -std=c++17 -O1 -fPIC -Wno-deprecated-declarations
ifeq ($(UNAME_S),Darwin)
    OMP_LIB := /opt/homebrew/opt/llvm/lib
    LDFLAGS_SHARED = -ldl -L$(OMP_LIB) -lomp -Wl,-rpath,$(OMP_LIB) -Wl,-install_name,@rpath/libdrace.so -Wl,-undefined,dynamic_lookup
else
    LDFLAGS_SHARED = -ldl
endif

buildLibrary: drace_c.cpp drace_ompt.cpp drace_c.h drace.hpp
	mkdir -p ../build
	$(CXX) -shared $(CXXFLAGS) drace_c.cpp drace_ompt.cpp -o ../build/libdrace.so $(LDFLAGS_SHARED)

clean:
	rm -rf ../build
