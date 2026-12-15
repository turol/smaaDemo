# example of local configuration
# copy to local.mk


# location of source
TOPDIR:=..


LTO:=n
ASAN:=n
TSAN:=n
UBSAN:=n

RENDERER:=vulkan
SDL:=2
GL_LOADER:=epoxy

INTERNAL_glslang:=y
LDLIBS_glslang:=

INTERNAL_spirv-cross:=y
LDLIBS_spirv-cross:=

INTERNAL_spirv-headers:=y

INTERNAL_spirv-tools:=y
LDLIBS_spirv-tools:=


# compiler options etc
CXX:=g++
CC:=gcc
PYTHON:=/usr/bin/python
CLANG_TIDY:=clang-tidy

WIN32:=n


CFLAGS:=-g -Wall -Wextra -Werror -Wshadow
CFLAGS+=-Wabi
CFLAGS+=-Walloca
CFLAGS+=-Wcast-align
CFLAGS+=-Wcast-qual
CFLAGS+=-Wdisabled-optimization
CFLAGS+=-Wdouble-promotion
CFLAGS+=-Wfloat-conversion
CFLAGS+=-Wfloat-equal
CFLAGS+=-Wformat-nonliteral
CFLAGS+=-Wformat-security
CFLAGS+=-Wformat-signedness
CFLAGS+=-Wformat-y2k
CFLAGS+=-Winit-self
CFLAGS+=-Winvalid-pch
CFLAGS+=-Winvalid-utf8
CFLAGS+=-Wkeyword-macro
CFLAGS+=-Wmissing-include-dirs
CFLAGS+=-Wmultichar
CFLAGS+=-Woverlength-strings
CFLAGS+=-Wpacked
CFLAGS+=-Wpointer-arith
CFLAGS+=-Wredundant-decls
CFLAGS+=-Wstack-protector
CFLAGS+=-Wtrivial-auto-var-init
CFLAGS+=-Wundef
CFLAGS+=-Wunused-macros
CFLAGS+=-Wvariadic-macros
CFLAGS+=-Wwrite-strings
CFLAGS+=-Wzero-as-null-pointer-constant

# compiler-specific warning options
# can't check compiler here, it might be overridden by local.mk
CFLAGS_WARN_GCC_ONLY:=
CFLAGS_WARN_GCC_ONLY+=-Wanalyzer-symbol-too-complex
CFLAGS_WARN_GCC_ONLY+=-Wanalyzer-too-complex
CFLAGS_WARN_GCC_ONLY+=-Warith-conversion
CFLAGS_WARN_GCC_ONLY+=-Wauto-profile
CFLAGS_WARN_GCC_ONLY+=-Wduplicated-branches
CFLAGS_WARN_GCC_ONLY+=-Wduplicated-cond
CFLAGS_WARN_GCC_ONLY+=-Wflex-array-member-not-at-end
CFLAGS_WARN_GCC_ONLY+=-Wlogical-op
CFLAGS_WARN_GCC_ONLY+=-Wopenacc-parallelism
CFLAGS_WARN_GCC_ONLY+=-Wshadow=compatible-local
CFLAGS_WARN_GCC_ONLY+=-Wshadow=local
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-attribute=cold
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-attribute=const
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-attribute=format
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-attribute=malloc
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-attribute=noreturn
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-attribute=pure
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-final-methods
CFLAGS_WARN_GCC_ONLY+=-Wsuggest-final-types
CFLAGS_WARN_GCC_ONLY+=-Wvector-operation-performance

CFLAGS_WARN_CLANG_ONLY:=  # TODO: stuff here

# TODO: enable these
#CFLAGS+=-Walloc-zero  # warning from stb_image with ubsan enabled, even with -w
#CFLAGS+=-Wcast-align=strict  # false positive in VulkanRenderer.cpp, casting pointer with known alignment
#CFLAGS+=-Wconversion  # lots of these
#CFLAGS+=-Wdate-time  # problem in pcg-cpp, needs to be fixed upstream?
#CFLAGS+=-Wnull-dereference  # lots of false positive from stl
#CFLAGS+=-Wpadded
#CFLAGS+=-Wsign-conversion
#CFLAGS+=-Wsuggest-attribute=returns_nonnull  # complains even with the attribute present
#CFLAGS+=-Wswitch-default
#CFLAGS+=-Wuseless-cast

CFLAGS+=-Wno-unused-local-typedefs
OPTFLAGS:=-O
OPTFLAGS+=-ffast-math

# convert -I include path to -isystem to avoid getting warnings from SDL headers
CFLAGS_sdl2:=$(shell sdl2-config --cflags | sed 's/-I/-isystem/g')
CFLAGS_sdl3:=$(shell pkg-config --cflags sdl3 | sed 's/-I/-isystem/g')


# lazy assignment because CFLAGS is changed later
CXXFLAGS=$(CFLAGS)
CXXFLAGS+=-std=c++17
CXXFLAGS+=-Wextra-semi
CXXFLAGS+=-Wzero-as-null-pointer-constant


LDFLAGS:=-g -Wl,-rpath,. -Wl,-rpath,/usr/local/lib:./lib32
LDLIBS:=-lpthread
LDLIBS_sdl2:=$(shell sdl2-config --libs)
LDLIBS_sdl3:=$(shell pkg-config --libs sdl3)
LDLIBS_epoxy:=$(shell pkg-config --libs epoxy)
LDLIBS_opengl:=-lGL
LDLIBS_vulkan:=-lvulkan

LTOCFLAGS:=-flto -fuse-linker-plugin -fno-fat-lto-objects
LTOLDFLAGS:=-flto -fuse-linker-plugin


OBJSUFFIX:=.o
EXESUFFIX:=-bin
