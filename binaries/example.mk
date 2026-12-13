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
