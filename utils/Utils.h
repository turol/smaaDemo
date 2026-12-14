/*
Copyright (c) 2015-2024 Alternative Games Ltd / Turo Lamminen

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
*/


#ifndef UTILS_H
#define UTILS_H


#include <cassert>
#include <cinttypes>

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <fmt/base.h>
#include <fmt/compile.h>

#include <hedley/hedley.h>


#ifdef __clang__

#define LIFETIMEBOUND [[clang::lifetimebound]]

#else // __clang__

#define LIFETIMEBOUND

#endif // __clang__


#ifdef _MSC_VER

#define fileno _fileno
#define UNUSED
#define DEBUG_ASSERTED

#define strncasecmp strnicmp

#define __PRETTY_FUNCTION__  __FUNCTION__

#else   // _MSC_VER

#define UNUSED        __attribute__((unused))


#endif  // _MSC_VER


#ifdef NDEBUG

#define DEBUG_ASSERTED UNUSED
#define LOG_TODO(str)


#else  // NDEBUG


#define DEBUG_ASSERTED

#define LOG_TODO(str)                                                                                           \
	{                                                                                                           \
		static bool seen = false;                                                                               \
		if (!seen) {                                                                                            \
			logWriteFmt(FMT_COMPILE("TODO: {} in {} at {}:{}"), str, __PRETTY_FUNCTION__, __FILE__,  __LINE__);  \
			seen = true;                                                                                        \
		}                                                                                                       \
	}


#endif  // NDEBUG


#define LOG(msg, ...)        logWriteFmt(FMT_COMPILE(msg), ##__VA_ARGS__)
#define LOG_ERROR(msg, ...)  logWriteErrorFmt(FMT_COMPILE(msg), ##__VA_ARGS__)


void logInit(std::string logfile = "");
void logWrite(std::string_view message);
void logWriteError(std::string_view message);

template <typename S, typename... Args>
static void logWriteFmt(const S &format, const Args & ... args) {
	logWrite(fmt::format(format, args...));
}

template <typename S, typename... Args>
static void logWriteErrorFmt(const S &format, const Args & ... args) {
	logWriteError(fmt::format(format, args...));
}

void logShutdown();
void logFlush();


#define THROW_ERROR(msg, ...)                                                    \
	{                                                                            \
		std::string errorMessage = fmt::format(FMT_COMPILE(msg), ##__VA_ARGS__);  \
		logWriteError(errorMessage);                                             \
		throw std::runtime_error(errorMessage);                                  \
	}


std::vector<char> readTextFile(std::string filename);
std::vector<char> readFile(std::string filename);
void writeFile(const std::string &filename, const void *contents, size_t size);
bool fileExists(const std::string &filename);
int64_t getFileTimestamp(const std::string &filename);

// From https://graphics.stanford.edu/~seander/bithacks.html#DetermineIfPowerOf2
static inline bool isPow2(unsigned int value) {
	return (value & (value - 1)) == 0;
}


// https://graphics.stanford.edu/~seander/bithacks.html#RoundUpPowerOf2
static inline uint32_t nextPow2(unsigned int v) {
	v--;
	v |= v >> 1;
	v |= v >> 2;
	v |= v >> 4;
	v |= v >> 8;
	v |= v >> 16;
	v++;

	return v;
}


HEDLEY_CONST static inline uint64_t gcd(uint64_t a, uint64_t b) {
	while (a != 0) {
		uint64_t c = a;
		a = b % a;
		b = c;
	}
	return b;
}


static inline uint32_t popCount(uint32_t v) {

#ifdef __GNUC__

	uint32_t retval = static_cast<uint32_t>(__builtin_popcount(v));

#elif defined(_MSC_VER)

	uint32_t retval = __popcnt(v);

#else // __GNUC__

	uint32_t retval = 0;
	while (v != 0) {
		retval++;
		v = v & (v - 1);
	}

#endif  // __GNUC__

	return retval;
}


#define OPTIMIZED_FOREACHBIT 1


#if OPTIMIZED_FOREACHBIT


#ifdef __GNUC__


template <typename F>
void forEachSetBit(uint32_t v_, F &&f) {
	uint32_t value = v_;

	while (value != 0) {
		uint32_t bit = static_cast<uint32_t>(__builtin_ctz(value));
		uint32_t mask = 1U << bit;

		assert((value & mask) != 0);
		f(bit, mask);

		uint32_t DEBUG_ASSERTED oldValue = value;
		value ^= mask;
		assert(value < oldValue);
	}
}


#else // __GNUC__


template <typename F>
void forEachSetBit(uint32_t v_, F &&f) {
	unsigned long value = v_;

	unsigned long bit = 0;
	while (_BitScanForward(&bit, value)) {
		uint32_t mask = 1U << bit;

		assert((value & mask) != 0);
		f(bit, mask);

		uint32_t oldValue = value;
		value ^= mask;
		assert(value < oldValue);
	}
}


#endif // __GNUC__


#else  // OPTIMIZED_FOREACHBIT


template <typename F>
void forEachSetBit(uint32_t v_, F &&f) {
	uint32_t value = v_;

	uint32_t bit = 0;
	while (value != 0) {
		uint32_t mask = 1 << bit;
		if ((value & mask) != 0) {
			f(bit, mask);

			uint32_t oldValue = value;
			value ^= mask;
			assert(value < oldValue);
		}

		bit++;
	}
}


#endif  // OPTIMIZED_FOREACHBIT


#endif  // UTILS_H
