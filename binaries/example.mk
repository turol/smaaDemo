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
CFLAGS+=-Wcast-qual
CFLAGS+=-Wdisabled-optimization
CFLAGS+=-Wfloat-conversion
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

# GCC only
ifeq (,$(findstring gcc,$(CC)))
CFLAGS+=-Walloc-zero
CFLAGS+=-Wanalyzer-symbol-too-complex
CFLAGS+=-Wanalyzer-too-complex
CFLAGS+=-Wauto-profile
CFLAGS+=-Wduplicated-branches
CFLAGS+=-Wduplicated-cond
CFLAGS+=-Wflex-array-member-not-at-end
CFLAGS+=-Wlogical-op
CFLAGS+=-Wopenacc-parallelism
CFLAGS+=-Wshadow=compatible-local
CFLAGS+=-Wshadow=local
CFLAGS+=-Wsuggest-attribute=cold
CFLAGS+=-Wsuggest-attribute=format
CFLAGS+=-Wsuggest-attribute=noreturn
CFLAGS+=-Wsuggest-attribute=returns_nonnull
CFLAGS+=-Wsuggest-final-methods
CFLAGS+=-Wsuggest-final-types
CFLAGS+=-Wvector-operation-performance
endif  # gcc

# TODO: enable these
#CFLAGS+=-Warith-conversion
#CFLAGS+=-Wcast-align
#CFLAGS+=-Wcast-align=strict
#CFLAGS+=-Wconversion
#CFLAGS+=-Wdate-time  # problem in pcg-cpp, needs to be fixed upstream?
#CFLAGS+=-Wdouble-promotion
#CFLAGS+=-Wfloat-equal
#CFLAGS+=-Wnull-dereference
#CFLAGS+=-Wpadded
#CFLAGS+=-Wsign-conversion
#CFLAGS+=-Wsuggest-attribute=const
#CFLAGS+=-Wsuggest-attribute=malloc
#CFLAGS+=-Wsuggest-attribute=pure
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
