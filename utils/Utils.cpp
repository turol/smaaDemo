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


#include <cassert>
#include <cerrno>
#include <cstring>

#include <sys/stat.h>

#include <stdexcept>

#include "Utils.h"

#ifdef USE_SDL3
#include <SDL3/SDL.h>
#else  // USE_SDL3
#include <SDL.h>
#endif  // USE_SDL3


struct FILEDeleter {
	void operator()(FILE *f) { fclose(f); }
};


static FILE *logFile;


#ifdef __EMSCRIPTEN__


void logInit(std::string /* logFileName */) {
	assert(!logFile);

	// no log file on emscripten
}


#else  // __EMSCRIPTEN__


void logInit(std::string logFileName) {
	assert(!logFile);

	if (logFileName.empty()) {
		char *logFilePath = SDL_GetPrefPath("", "SMAADemo");
		if (logFilePath == nullptr) {
			THROW_ERROR("SDL_GetPrefPath failed")
		}
		logFileName = logFilePath;
		SDL_free(logFilePath);
		logFileName += "logfile.txt";
	}
	fmt::print("Logging to {}\n", logFileName);
	logFile = fopen(logFileName.c_str(), "wb");
}


#endif  // __EMSCRIPTEN__


void logWrite(std::string_view message) {
	// Write to console if opening log file failed
	FILE *f = logFile ? logFile : stdout;
	fwrite(message.data(), 1, message.size(), f);
	fputc('\n', f);
}


void logWriteError(std::string_view message) {
	// Write to log and stderr
	if (logFile) {
		fwrite(message.data(), 1, message.size(), logFile);
		fputc('\n', logFile);
		fflush(logFile);
	}

	fwrite(message.data(), 1, message.size(), stderr);
	fputc('\n', stderr);
	fflush(stderr);
}


void logShutdown() {
	if (logFile) {
		fflush(logFile);
		fclose(logFile);
		logFile = nullptr;
	}
}


void logFlush() {
	FILE *f = logFile ? logFile : stdout;

	fflush(f);
}


std::vector<char> readTextFile(std::string filename) {
	std::unique_ptr<FILE, FILEDeleter> file(fopen(filename.c_str(), "rb"));

	if (!file) {
		THROW_ERROR("file not found {}", filename)
	}

	int fd = fileno(file.get());
	if (fd < 0) {
		THROW_ERROR("no fd")
	}

	struct stat statbuf;
	memset(&statbuf, 0, sizeof(struct stat));
	int retval = fstat(fd, &statbuf);
	if (retval < 0) {
		THROW_ERROR("fstat failed for \"{}\": {}", filename, strerror(errno))
	}

	unsigned int filesize = static_cast<unsigned int>(statbuf.st_size);
	// ensure NUL -termination
	std::vector<char> buf(filesize + 1, '\0');

	size_t ret = fread(&buf[0], 1, filesize, file.get());
	if (ret != filesize)
	{
		THROW_ERROR("fread failed")
	}

	return buf;
}


std::vector<char> readFile(std::string filename) {
	std::unique_ptr<FILE, FILEDeleter> file(fopen(filename.c_str(), "rb"));

	if (!file) {
		THROW_ERROR("file not found {}", filename)
	}

	int fd = fileno(file.get());
	if (fd < 0) {
		THROW_ERROR("no fd")
	}

	struct stat statbuf;
	memset(&statbuf, 0, sizeof(struct stat));
	int retval = fstat(fd, &statbuf);
	if (retval < 0) {
		THROW_ERROR("fstat failed for \"{}\": {}", filename,  strerror(errno))
	}

	unsigned int filesize = static_cast<unsigned int>(statbuf.st_size);
	std::vector<char> buf(filesize, '\0');

	size_t ret = fread(&buf[0], 1, filesize, file.get());
	if (ret != filesize)
	{
		THROW_ERROR("fread failed")
	}

	return buf;
}


void writeFile(const std::string &filename, const void *contents, size_t size) {
	std::unique_ptr<FILE, FILEDeleter> file(fopen(filename.c_str(), "wb"));

	fwrite(contents, 1, size, file.get());
}


bool fileExists(const std::string &filename) {
	std::unique_ptr<FILE, FILEDeleter> file(fopen(filename.c_str(), "rb"));

	if (file) {
		return true;
	} else {
		return false;
	}
}


int64_t getFileTimestamp(const std::string &filename) {
	struct stat statbuf;
	memset(&statbuf, 0, sizeof(struct stat));
	int retval = stat(filename.c_str(), &statbuf);
	if (retval < 0) {
		THROW_ERROR("fstat failed for \"{}\": {}", filename, strerror(errno))
	}
	return statbuf.st_mtime;
}
