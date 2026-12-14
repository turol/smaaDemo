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


#ifdef RENDERER_OPENGL


#include <cassert>

#include <algorithm>
#include <vector>

#include <spirv_glsl.hpp>

#include <magic_enum/magic_enum_utility.hpp>

#include "Renderer.h"
#include "utils/Utils.h"
#include "RendererInternal.h"

#include <glm/gtc/type_ptr.hpp> // glm::value_ptr


#ifdef GL_GLEXT_PROTOTYPES
// placeholders for emscripten


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glBindImageTexture(GLuint /* unit */, GLuint /* texture */, GLint /* level */, GLboolean /* layered */, GLint /* layer */, GLenum /* access */, GLenum /* format */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glBufferStorage(GLenum /* target */, GLsizeiptr /* size */, const void * /* data */, GLbitfield /* flags */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glClearTexImage(GLuint /* texture */, GLint /* level */, GLenum /* format */, GLenum /* type */, const void * /* data */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glCreateSamplers(GLsizei /* n */, GLuint * /* samplers */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glCreateTextures(GLenum /* target */, GLsizei /* n */, GLuint * /* samplers */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glDispatchCompute(GLuint /* num_groups_x */, GLuint /* num_groups_y */, GLuint /* num_groups_z */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glDrawElementsBaseVertex(GLenum /* mode */, GLsizei /* count */, GLenum /* type */, const void * /* indices */, GLint /* basevertex */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glPopDebugGroup(void) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glPushDebugGroup(GLenum /* source */, GLuint /* id */, GLsizei /* length */, const GLchar * /* message */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void *APIENTRY glMapBufferRange(GLenum /* target */, GLintptr /* offset */, GLsizeiptr /* length */, GLbitfield /* access */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE_RETURN(nullptr);

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);
	return nullptr;

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glObjectLabel(GLenum /* identifier */, GLuint /* name */, GLsizei /* length */, const GLchar * /* label */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glTexStorage2DMultisample(GLenum /* target */, GLsizei /* levels */, GLenum /* internalformat */, GLsizei /* width */, GLsizei /* height */, GLboolean /* fixedsamplelocations */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI void APIENTRY glTextureView(GLuint /* texture */, GLenum /* target */, GLuint /* origtexture */, GLenum /* internalformat */, GLuint /* minlevel */, GLuint /* numlevels */, GLuint /* minlayer */, GLuint /* numlayers */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE();

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);

#endif  // NDEBUG
}


HEDLEY_ALWAYS_INLINE GLAPI GLboolean APIENTRY glUnmapBuffer(GLenum /* target */) {
#ifdef NDEBUG

	HEDLEY_UNREACHABLE_RETURN(true);

#else  // NDEBUG

	LOG_ERROR("Unsupported function {}", __FUNCTION__);
	return true;

#endif  // NDEBUG
}


#endif  // GL_GLEXT_PROTOTYPES


namespace renderer {


void GLAPIENTRY glDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei /* length */, const GLchar *message, const void * /* userParam */);


static void pushString(std::vector<char> &v, std::string_view str) {
	v.insert(v.end(), str.begin(), str.end());
}


static GLenum bufferTarget(BufferUsageSet usage) {
	GLenum target = GL_NONE;

	LOG_TODO("some buffers can have multiple usage bits, handle that")
	magic_enum::enum_for_each<BufferUsage>([&] (auto u) {
		// this is ugly but it makes the compiler check completeness of the switch
		if (!usage.test(u)) { return; }

		switch (u) {
		case BufferUsage::Index:
			assert(target == GL_NONE);
			target = GL_ELEMENT_ARRAY_BUFFER;
			break;

		case BufferUsage::IndirectParameter:
			assert(target == GL_NONE);
			target = GL_DISPATCH_INDIRECT_BUFFER;
			break;

		case BufferUsage::Uniform:
			assert(target == GL_NONE);
			target = GL_UNIFORM_BUFFER;
			break;

		case BufferUsage::Storage:
			assert(target == GL_NONE);
			target = GL_SHADER_STORAGE_BUFFER;
			break;

		case BufferUsage::Vertex:
			assert(target == GL_NONE);
			target = GL_ARRAY_BUFFER;
			break;
		}
	});

	assert(target != GL_NONE);
	return target;
}


std::vector<char> RendererImpl::spirv2glsl(std::string_view name, const ShaderMacros &macros, spirv_cross::CompilerGLSL &glsl) {
	std::string src_ = glsl.compile();

	std::vector<char> result;

#ifdef __EMSCRIPTEN__
	// chrome glsl requires #version to be the very first line
	result.insert(result.end(), src_.begin(), src_.end());

#endif  //  __EMSCRIPTEN__

	{
		size_t size = src_.size() + 3 + name.size() + 1;
		for (const auto &macro : macros.impl) {
			size += 3 + macro.key.size() + 1;
			if (!macro.value.empty()) {
				size += 1 + macro.value.size();
			}
		}

		result.reserve(size);

		pushString(result, "// ");
		pushString(result, name);
		result.push_back('\n');

		for (const auto &macro : macros.impl) {
			pushString(result, "// ");
			pushString(result, macro.key);
			if (!macro.value.empty()) {
				pushString(result, "=");
				pushString(result, macro.value);
			}
			result.push_back('\n');
		}
	}

#ifndef __EMSCRIPTEN__

	result.insert(result.end(), src_.begin(), src_.end());

#endif  //  __EMSCRIPTEN__

	return result;
}


GLuint RendererImpl::createShader(GLenum type, const std::string &name, const ShaderMacros &macros, spirv_cross::CompilerGLSL &glsl) {
	assert(type == GL_VERTEX_SHADER || type == GL_FRAGMENT_SHADER || type == GL_COMPUTE_SHADER);

	std::vector<char> src = spirv2glsl(name, macros, glsl);

	const char *sourcePointer = &src[0];
	GLint sourceLen = src.size();

	GLuint shader = glCreateShader(type);
	glShaderSource(shader, 1, &sourcePointer, &sourceLen);
	glCompileShader(shader);

	LOG_TODO("defer checking to enable multithreaded shader compile")
	GLint status = 0;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

	{
		GLint infoLogLen = 0;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLogLen);
		if (infoLogLen != 0) {
			std::vector<char> infoLog(infoLogLen + 1, '\0');
			LOG_TODO("better logging")
			glGetShaderInfoLog(shader, infoLogLen, nullptr, &infoLog[0]);
			if (infoLog[0] != '\0') {
				LOG("shader \"{}\" info log:\n{}\ninfo log end", name, &infoLog[0]);
				logFlush();
			}
		}
	}

	if (status != GL_TRUE) {
		glDeleteShader(shader);
		THROW_ERROR("shader compile failed")
	}

	return shader;
}


HEDLEY_CONST static GLenum blendFunc(BlendFunc b) {
	switch (b) {
	case BlendFunc::Zero:
		return GL_ZERO;

	case BlendFunc::One:
		return GL_ONE;

	case BlendFunc::Constant:
		return GL_CONSTANT_ALPHA;

	case BlendFunc::SrcAlpha:
		return GL_SRC_ALPHA;

	case BlendFunc::OneMinusSrcAlpha:
		return GL_ONE_MINUS_SRC_ALPHA;

	}

	HEDLEY_UNREACHABLE();
	return GL_NONE;
}


HEDLEY_CONST static GLenum glIndexFormat(IndexFormat indexFormat) {
	switch (indexFormat) {
	case IndexFormat::b16:
		return GL_UNSIGNED_SHORT;

	case IndexFormat::b32:
		return GL_UNSIGNED_INT;

	}

	HEDLEY_UNREACHABLE();
	return GL_NONE;
}


HEDLEY_PURE static unsigned int glIndexSize(IndexFormat indexFormat) {
	switch (indexFormat) {
	case IndexFormat::b16:
		return 2;

	case IndexFormat::b32:
		return 4;

	}

	HEDLEY_UNREACHABLE_RETURN(0);
}

HEDLEY_CONST static GLenum glTexFormat(Format format) {
	switch (format) {
	case Format::Invalid:
		HEDLEY_UNREACHABLE();

	case Format::R8:
		return GL_R8;

	case Format::RG8:
		return GL_RG8;

	case Format::RGB8:
		return GL_RGB8;

	case Format::RGBA8:
		return GL_RGBA8;

	case Format::sRGBA8:
		return GL_SRGB8_ALPHA8;

	// OpenGL doesn't really support these but Vulkan requires them...
	case Format::BGRA8:
		abort();
		return GL_NONE;

	case Format::sBGRA8:
		abort();
		return GL_NONE;

	case Format::RG16Float:
		return GL_RG16F;

	case Format::RGBA16Float:
		return GL_RGBA16F;

	case Format::RGBA32Float:
		return GL_RGBA32F;

	case Format::Depth16:
		return GL_DEPTH_COMPONENT16;

	case Format::Depth16S8:
		return GL_DEPTH24_STENCIL8;

	case Format::Depth24S8:
		return GL_DEPTH24_STENCIL8;

	case Format::Depth24X8:
		return GL_DEPTH_COMPONENT24;

	case Format::Depth32Float:
		return GL_DEPTH_COMPONENT32F;

	}

	HEDLEY_UNREACHABLE();
}


HEDLEY_CONST static GLenum glTexBaseFormat(Format format) {
	switch (format) {
	case Format::Invalid:
		HEDLEY_UNREACHABLE();

	case Format::R8:
		return GL_RED;

	case Format::RG8:
	case Format::RG16Float:
		return GL_RG;

	case Format::RGB8:
		return GL_RGB;

	case Format::RGBA8:
	case Format::RGBA16Float:
	case Format::RGBA32Float:
		return GL_RGBA;

	case Format::sRGBA8:
		return GL_RGBA;

	case Format::BGRA8:
	case Format::sBGRA8:
		return GL_BGRA;

	case Format::Depth16:
		// not supposed to use this format here
		assert(false);
		return GL_NONE;

	case Format::Depth16S8:
		// not supposed to use this format here
		assert(false);
		return GL_NONE;

	case Format::Depth24S8:
		// not supposed to use this format here
		assert(false);
		return GL_NONE;

	case Format::Depth24X8:
		// not supposed to use this format here
		assert(false);
		return GL_NONE;

	case Format::Depth32Float:
		// not supposed to use this format here
		assert(false);
		return GL_NONE;

	}

	HEDLEY_UNREACHABLE();
}


static const char *errorSource(GLenum source)
{
	switch (source)
	{
	case GL_DEBUG_SOURCE_API:
		return "API";

	case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
		return "window system";

	case GL_DEBUG_SOURCE_SHADER_COMPILER:
		return "shader compiler";

	case GL_DEBUG_SOURCE_THIRD_PARTY:
		return "third party";

	case GL_DEBUG_SOURCE_APPLICATION:
		return "application";

	case GL_DEBUG_SOURCE_OTHER:
		return "other";

	default:
		break;
	}

	return "unknown source";
}


static const char *errorType(GLenum type)
{
	switch (type)
	{
	case GL_DEBUG_TYPE_ERROR:
	case GL_DEBUG_CATEGORY_API_ERROR_AMD:
		return "error";

	case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
	case GL_DEBUG_CATEGORY_DEPRECATION_AMD:
		return "deprecated behavior";

	case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
	case GL_DEBUG_CATEGORY_UNDEFINED_BEHAVIOR_AMD:
		return "undefined behavior";

	case GL_DEBUG_TYPE_PORTABILITY:
		return "portability";

	case GL_DEBUG_TYPE_PERFORMANCE:
	case GL_DEBUG_CATEGORY_PERFORMANCE_AMD:
		return "performance";

	case GL_DEBUG_TYPE_OTHER:
	case GL_DEBUG_CATEGORY_OTHER_AMD:
		return "other";

	case GL_DEBUG_CATEGORY_WINDOW_SYSTEM_AMD:
		return "window system error";

	case GL_DEBUG_CATEGORY_SHADER_COMPILER_AMD:
		return "shader compiler error";

	case GL_DEBUG_CATEGORY_APPLICATION_AMD:
		return "application error";

	default:
		break;

	}

	return "unknown type";
}


void GLAPIENTRY glDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei /* length */, const GLchar *message, const void * /* userParam */)
{
	switch (severity)
	{
	case GL_DEBUG_SEVERITY_HIGH_ARB:
		LOG("GL error from {} type {}: ({}) {}", errorSource(source), errorType(type), id, message);
		break;

	case GL_DEBUG_SEVERITY_MEDIUM_ARB:
		LOG("GL warning from {} type {}: ({}) {}", errorSource(source), errorType(type), id, message);
		break;

	case GL_DEBUG_SEVERITY_LOW_ARB:
		LOG("GL debug from {} type {}: ({}) {}", errorSource(source), errorType(type), id, message);
		break;

	case GL_DEBUG_SEVERITY_NOTIFICATION:
		if (type != GL_DEBUG_TYPE_PUSH_GROUP && type != GL_DEBUG_TYPE_POP_GROUP) {
			LOG("GL notice from {} type {}: ({}) {}", errorSource(source), errorType(type), id, message);
		}
		break;

	default:
		LOG("GL error of unknown severity {:#04x} from {} type {}: ({}) {}", severity, errorSource(source), errorType(type), id, message);
		break;
	}
}



void mergeShaderResources(ShaderResources &first, const ShaderResources &second) {
	for (unsigned int i = 0; i < second.ubos.size(); i++) {
		DSIndex idx = second.ubos.at(i);
		if (i < first.ubos.size()) {
			DSIndex other = first.ubos.at(i);
			if (idx != other) {
				THROW_ERROR("mismatch when merging shader UBOs, {} is ({}, {}) when expecting ({}, {})", i, idx.set, idx.binding, other.set, other.binding)
			}
		} else {
			first.ubos.push_back(idx);
		}
	}

	for (unsigned int i = 0; i < second.ssbos.size(); i++) {
		DSIndex idx = second.ssbos.at(i);
		if (i < first.ssbos.size()) {
			DSIndex other = first.ssbos.at(i);
			if (idx != other) {
				THROW_ERROR("mismatch when merging shader SSBOs, {} is ({}, {}) when expecting ({}, {})", i, idx.set, idx.binding, other.set, other.binding)
			}
		} else {
			first.ssbos.push_back(idx);
		}
	}

	for (unsigned int i = 0; i < second.textures.size(); i++) {
		DSIndex idx = second.textures.at(i);
		if (i < first.textures.size()) {
			DSIndex other = first.textures.at(i);
			if (idx != other) {
				THROW_ERROR("mismatch when merging shader textures, {} is ({}, {}) when expecting ({}, {})", i, idx.set, idx.binding, other.set, other.binding)
			}
		} else {
			first.textures.push_back(idx);
		}
	}

	for (unsigned int i = 0; i < second.samplers.size(); i++) {
		DSIndex idx = second.samplers.at(i);
		if (i < first.samplers.size()) {
			DSIndex other = first.samplers.at(i);
			if (idx != other) {
				THROW_ERROR("mismatch when merging shader textures, {} is ({}, {}) when expecting ({}, {})", i, idx.set, idx.binding, other.set, other.binding)
			}
		} else {
			first.samplers.push_back(idx);
		}
	}
}


RendererImpl::RendererImpl(const RendererDesc &desc)
: RendererBase(desc)
, gles(desc.gles)
{
	{
		SDL_version version;

		memset(&version, 0, sizeof(version));
		SDL_VERSION(&version)
		LOG("Compiled against SDL version {}.{}.{}", version.major, version.minor, version.patch);

		memset(&version, 0, sizeof(version));
		SDL_GetVersion(&version);
		LOG("Runtime SDL version {}.{}.{}", version.major, version.minor, version.patch);
	}

	{
		int retval = SDL_Init(SDL_INIT_TIMER | SDL_INIT_VIDEO | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER);
		if (retval != 0) {
			THROW_ERROR("SDL_Init failed: {}", SDL_GetError())
		}
	}

	LOG_TODO("highdpi")
	LOG_TODO("check errors")

	unsigned int glAttr  = SDL_GL_CONTEXT_PROFILE_CORE;
	unsigned int glMajor = 4;
	unsigned int glMinor = 5;
	if (desc.gles) {
		glAttr  = SDL_GL_CONTEXT_PROFILE_ES;
		glMajor = 3;
		glMinor = 0;
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, glMajor);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, glMinor);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, glAttr);

	LOG_TODO("figure out why emscripten doesn't like sRGB")
#ifndef __EMSCRIPTEN__
	SDL_GL_SetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1);
#endif  // __EMSCRIPTEN__

	bool wantKHRDebug = debug || tracing;
	if (wantKHRDebug) {
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
	}
	if (desc.robustness) {
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_ROBUST_ACCESS_FLAG);
	}

	SDL_DisplayMode mode;
	memset(&mode, 0, sizeof(mode));
	int numDisplays = SDL_GetNumVideoDisplays();
	LOG("Number of displays detected: {}", numDisplays);

	for (int i = 0; i < numDisplays; i++) {
		int retval = SDL_GetDesktopDisplayMode(i, &mode);
		if (retval == 0) {
			LOG("Desktop mode for display {}: {}x{}, refresh {} Hz", i, mode.w, mode.h, mode.refresh_rate);
			currentRefreshRate = mode.refresh_rate;
		} else {
			LOG("Failed to get desktop display mode for display {}", i);
		}

		int numModes = SDL_GetNumDisplayModes(i);
		LOG("Number of display modes for display {} : {}", i, numModes);

		for (int j = 0; j < numModes; j++) {
			SDL_GetDisplayMode(i, j, &mode);
			LOG("Display mode {} : width {}, height {}, BPP {}, refresh {} Hz", j, mode.w, mode.h, SDL_BITSPERPIXEL(mode.format), mode.refresh_rate);
			maxRefreshRate = std::max(static_cast<unsigned int>(mode.refresh_rate), maxRefreshRate);
		}
	}

	int flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;

	if (desc.swapchain.fullscreen) {
		flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
	}

	window = SDL_CreateWindow((desc.applicationName + " (OpenGL)").c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, desc.swapchain.width, desc.swapchain.height, flags);

	if (!window) {
		THROW_ERROR("SDL_CreateWindow failed: {}", SDL_GetError())
	}

	context = SDL_GL_CreateContext(window);

	{
		int value = -1;
		SDL_GL_GetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, &value);
		LOG("sRGB framebuffer: {}", value);
		features.sRGBFramebuffer = value;
	}

	{
		int major = -1, minor = -1;
		SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &major);
		SDL_GL_GetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, &minor);
		LOG("Actual GL context version: {}.{}", major, minor);
	}

	bool vsync = false;
	int retval = 0;
	switch (desc.swapchain.vsync) {
	case VSync::LateSwapTear:
		retval = SDL_GL_SetSwapInterval(-1);
		if (retval != 0) {
			LOG("Failed to set late swap tearing vsync: {}", SDL_GetError());
		} else {
			vsync = true;
			break;
		}
		HEDLEY_FALL_THROUGH;

	case VSync::On:
		retval = SDL_GL_SetSwapInterval(1);
		if (retval != 0) {
			LOG("Failed to set vsync: {}", SDL_GetError());
		} else {
			vsync = true;
		}
		break;

	case VSync::Off:
		retval = SDL_GL_SetSwapInterval(0);
		if (retval != 0) {
			LOG("Failed to disable vsync: {}", SDL_GetError());
		} else {
			vsync = false;
		}
		break;

	}

	LOG("VSync is {}", vsync ? "on" : "off");

	LOG_TODO("call SDL_GL_GetDrawableSize, log GL attributes etc.")

#ifdef USE_GLEW
	glewExperimental = true;
	glewInit();
#endif  // USE_GLEW

	LOG("GL vendor: \"{}\"",    reinterpret_cast<const char *>(glGetString(GL_VENDOR)));
	LOG("GL renderer: \"{}\"",  reinterpret_cast<const char *>(glGetString(GL_RENDERER)));
	LOG("GL version: \"{}\"",   reinterpret_cast<const char *>(glGetString(GL_VERSION)));
	const char *glslVersionString = reinterpret_cast<const char *>(glGetString(GL_SHADING_LANGUAGE_VERSION));
	LOG("GLSL version: \"{}\"", glslVersionString);

	if (GL_SUPPORTED_VERSION(4, 3) || GL_SUPPORTED_EXT(ARB_shader_storage_buffer_object)) {
		features.SSBOSupported = true;
		LOG("Shader storage buffer supported");
	} else {
		features.SSBOSupported = false;
		LOG("Shader storage buffer not supported");
	}

#ifdef USE_GLEW

	if (!GL_SUPPORTED_EXT(ARB_buffer_storage)) {
		THROW_ERROR("ARB_buffer_storage not found")
	}

	if (!(GL_SUPPORTED_EXT(ARB_texture_view) || GL_SUPPORTED_VERSION(4, 3))) {
		THROW_ERROR("ARB_texture_view not found")
	}

	if (!GL_SUPPORTED_EXT(ARB_texture_storage_multisample)) {
		THROW_ERROR("ARB_texture_storage_multisample not found")
	}

	if (gles) {
		if (strstr(glslVersionString, "3.20") != nullptr) {
			glslVersion = 320;
		} else if (strstr(glslVersionString, "3.10") != nullptr) {
			glslVersion = 310;
		} else if (strstr(glslVersionString, "3.00") != nullptr) {
			glslVersion = 300;
		} else {
			glslVersion = 200;
		}
	} else {
		if (GL_SUPPORTED_VERSION(4, 0)) {
			glslVersion      = 400;
		}

		if (GL_SUPPORTED_VERSION(4, 1)) {
			glslVersion      = 410;
		}

		if (GL_SUPPORTED_VERSION(4, 2)) {
			glslVersion      = 420;
		}

		if (GL_SUPPORTED_VERSION(4, 3)) {
			glslVersion      = 430;
		}

		if (GL_SUPPORTED_VERSION(4, 4)) {
			glslVersion      = 440;
		}

		if (GL_SUPPORTED_VERSION(4, 5)) {
			glslVersion      = 450;
		}
	}

#elif defined(__EMSCRIPTEN__)

	glslVersion = 300;

#else  // USE_GLEW

	if (!(GL_SUPPORTED_EXT(ARB_buffer_storage) || GL_SUPPORTED_EXT(EXT_buffer_storage))) {
		THROW_ERROR("ARB_buffer_storage or EXT_buffer_storage not found")
	}

	if (!(GL_SUPPORTED_EXT(ARB_texture_view) || GL_SUPPORTED_EXT(EXT_texture_view) || GL_SUPPORTED_VERSION(4, 3))) {
		THROW_ERROR("ARB_texture_view or EXT_texture_view not found")
	}

	if (gles) {
		LOG_TODO("Check GL ES 3.1")
	} else {
		if (!GL_SUPPORTED_EXT(ARB_texture_storage_multisample)) {
			THROW_ERROR("ARB_texture_storage_multisample not found")
		}
	}

	glslVersion = epoxy_glsl_version();

#endif  // USE_GLEW

	if (desc.gles) {
		features.computeShader = (glslVersion >= 310);
		LOG("Compute shaders {}supported", features.computeShader ? "" : "not ");
	} else {
		if (GL_SUPPORTED_VERSION(4, 3) || GL_SUPPORTED_EXT(ARB_compute_shader)) {
			features.computeShader = true;
			LOG("Compute shaders supported");
		} else {
			features.computeShader = false;
			LOG("Compute shaders not supported");
		}
	}

	if (wantKHRDebug) {
		if (!GL_SUPPORTED_EXT(KHR_debug)) {
			THROW_ERROR("KHR_debug not found")
		} else {
			LOG("KHR_debug found");
			if (debug) {
				glDebugMessageCallback(glDebugCallback, nullptr);
				glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);

				glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
			}
		}
	}

	LOG("Interesting GL values:");

#define GLVALUE(x)                   \
	{                                \
		GLint temp = -1;             \
		glGetIntegerv(x, &temp);     \
		LOG("{}: {}", "" #x, temp);  \
		glValues.emplace(x, temp);   \
	}

#ifdef __EMSCRIPTEN__

	// not supported on emscripten
	glValues.emplace(GL_MAX_COLOR_TEXTURE_SAMPLES, 1);
	glValues.emplace(GL_MAX_DEPTH_TEXTURE_SAMPLES, 1);
	glValues.emplace(GL_MAX_INTEGER_SAMPLES, 1);

#else  // __EMSCRIPTEN__

	GLVALUE(GL_MAX_COLOR_TEXTURE_SAMPLES)
	GLVALUE(GL_MAX_DEPTH_TEXTURE_SAMPLES)
	GLVALUE(GL_MAX_INTEGER_SAMPLES)

#endif  // __EMSCRIPTEN__

	GLVALUE(GL_MAX_TEXTURE_SIZE)
	GLVALUE(GL_NUM_PROGRAM_BINARY_FORMATS)
	GLVALUE(GL_NUM_SHADER_BINARY_FORMATS)
	GLVALUE(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT)

	if (features.computeShader) {
		GLVALUE(GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT)
	} else {
		glValues.emplace(GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT, 1);
	}

#undef GLVALUE

	uboAlign   = glValues[GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT];
	ssboAlign  = glValues[GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT];

	features.maxMSAASamples = std::min(glValues[GL_MAX_COLOR_TEXTURE_SAMPLES], glValues[GL_MAX_DEPTH_TEXTURE_SAMPLES]);
	features.maxTextureSize = glValues[GL_MAX_TEXTURE_SIZE];

	if (gles) {
		if (glslVersion >= 310) {
			features.texGather = true;
		} else {
			features.texGather = false;
		}
	} else {
		features.texGather = true;

		if (glslVersion >= 400) {
			spirvEnvironment = SPV_ENV_OPENGL_4_0;
		}

		if (glslVersion >= 410) {
			spirvEnvironment = SPV_ENV_OPENGL_4_1;
		}

		if (glslVersion >= 420) {
			spirvEnvironment = SPV_ENV_OPENGL_4_2;
		}

		if (glslVersion >= 430) {
			spirvEnvironment = SPV_ENV_OPENGL_4_3;
		}

		// There is no SPIR-V target env for OpenGL 4.4

		if (glslVersion >= 450) {
			spirvEnvironment = SPV_ENV_OPENGL_4_5;
		}
	}

#ifdef __EMSCRIPTEN__

	// webgl requires individual buffers
	bufferStrategy = BufferStrategy::Individual;

#else  //  __EMSCRIPTEN__

	// if tracing is on, disable persistent buffer because apitrace can't trace it
	if (tracing) {
		bufferStrategy = BufferStrategy::RingBuffer;
	}

#endif  //  __EMSCRIPTEN__

	LOG("Using SPIR-V target environment {}", magic_enum::enum_name(spirvEnvironment));
	LOG("Using GLSL version {}", glslVersion);

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	recreateSwapchain();
	recreateRingBuffer(desc.ephemeralRingBufSize);

	// swap once to get better traces
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	SDL_GL_SwapWindow(window);
}


void RendererImpl::recreateRingBuffer(unsigned int newSize) {
	assert(newSize > 0);

	bool persistentMapInUse = false;
	switch (bufferStrategy) {
	case BufferStrategy::RingBuffer:
		break;

	case BufferStrategy::MappedBuffer:
		persistentMapInUse = true;
		break;

	case BufferStrategy::Individual:
		return;
	}

	GLenum target = GL_UNIFORM_BUFFER;

	// if buffer already exists, free it after it's no longer in use
	if (ringBuffer) {
		assert(ringBufSize       != 0);

		if (persistentMapInUse) {
			glBindBuffer(target, ringBuffer);
			glUnmapBuffer(target);
			persistentMapping = nullptr;
		}

		auto result = buffers.add();
		frames.at(currentFrameIdx).ephemeralBuffers.push_back(result.second);

		Buffer &buffer = result.first;

		buffer.buffer          = ringBuffer;
		ringBuffer             = 0;

		buffer.ringBufferAlloc = false;
		buffer.offset          = 0;

		buffer.usage           = { BufferUsage::Index, BufferUsage::Uniform, BufferUsage::Storage, BufferUsage::Vertex };

		buffer.size            = ringBufSize;
		ringBufSize            = 0;

		ringBufPtr             = 0;
	}

	// set up ring buffer
	glGenBuffers(1, &ringBuffer);
	LOG_TODO("proper error checking")
	assert(ringBuffer != 0);
	assert(ringBufSize               == 0);
	assert(ringBufPtr                == 0);
	assert(persistentMapping         == nullptr);
	unsigned int bufferFlags = 0;
	ringBufSize        = newSize;

	if (!persistentMapInUse) {
		// need GL_DYNAMIC_STORAGE_BIT since we intend to glBufferSubData it
		bufferFlags |= GL_DYNAMIC_STORAGE_BIT;
	} else {
		LOG_TODO("do we need GL_DYNAMIC_STORAGE_BIT?")
		// spec seems to say only for glBufferSubData, not persistent mapping
		bufferFlags |= GL_MAP_WRITE_BIT;
		bufferFlags |= GL_MAP_PERSISTENT_BIT;
		bufferFlags |= GL_MAP_COHERENT_BIT;
	}

	// when tracing add read bit so qapitrace can see buffer contents
	if (tracing) {
		bufferFlags |= GL_MAP_READ_BIT;
	}

	glBindBuffer(target, ringBuffer);
	glBufferStorage(target, ringBufSize, nullptr, bufferFlags);
	if (persistentMapInUse) {
		persistentMapping = reinterpret_cast<char *>(glMapBufferRange(target, 0, ringBufSize, bufferFlags));
	}
}


RendererImpl::~RendererImpl() {
	if (bufferStrategy != BufferStrategy::Individual) {
		assert(ringBuffer != 0);
	}

	// wait for all pending frames to finish
	try {
		waitForDeviceIdle();
	} catch (std::exception &e) {
		LOG_ERROR("waitForDeviceIdle threw in destructor: \"{}\"", e.what());
	}

	for (unsigned int i = 0; i < frames.size(); i++) {
		auto &f = frames.at(i);
		assert(!f.outstanding);
		deleteFrameInternal(f);
	}
	frames.clear();

	switch (bufferStrategy) {
	case BufferStrategy::RingBuffer:
		assert(persistentMapping == nullptr);
		glDeleteBuffers(1, &ringBuffer);
		ringBuffer = 0;
		break;

	case BufferStrategy::MappedBuffer: {
		GLenum target = GL_UNIFORM_BUFFER;
		glBindBuffer(target, ringBuffer);
		glUnmapBuffer(target);
		glBindBuffer(target, 0);
		persistentMapping = nullptr;
		glDeleteBuffers(1, &ringBuffer);
		ringBuffer = 0;
	} break;

	case BufferStrategy::Individual:
		assert(persistentMapping == nullptr);

		break;
	}

	framebuffers.clearWith([](Framebuffer &fb) {
		assert(fb.fbo != 0);
		assert(fb.numSamples > 0);
		glDeleteFramebuffers(1, &fb.fbo);
		fb.fbo = 0;
		fb.numSamples = 0;
	} );

	renderPasses.clearWith([](RenderPass &) {
	} );

	renderTargets.clearWith([this](RenderTarget &rt) {
		assert(rt.texture);

		if (rt.helperFBO != 0) {
			glDeleteFramebuffers(1, &rt.helperFBO);
			rt.helperFBO = 0;
		}

		{
			auto &tex = this->textures.get(rt.texture);
			assert(tex.renderTarget);
			tex.renderTarget = false;
			glDeleteTextures(1, &tex.tex);
			tex.tex = 0;
		}

		this->textures.remove(std::move(rt.texture));
		rt.texture.reset();

		if (rt.additionalView) {
			auto &view = this->textures.get(rt.additionalView);
			assert(view.renderTarget);
			view.renderTarget = false;
			assert(view.tex != 0);
			glDeleteTextures(1, &view.tex);
			view.tex = 0;
			this->textures.remove(std::move(rt.additionalView));
			rt.additionalView.reset();
		}
	} );


	graphicsPipelines.clearWith([](GraphicsPipeline &p) {
		assert(p.shader != 0);
		glDeleteProgram(p.shader);
		p.shader = 0;
	} );

	vertexShaders.clearWith([](VertexShader &) {
	} );

	fragmentShaders.clearWith([](FragmentShader &) {
	} );

	textures.clearWith([](Texture &tex) {
		assert(!tex.renderTarget);
		assert(tex.tex != 0);
		assert(tex.target != GL_NONE);
		assert(tex.usage.any());

		glDeleteTextures(1, &tex.tex);
		tex.tex = 0;
		tex.target = GL_NONE;
		tex.format = Format::Invalid;
		tex.usage.reset();
	} );

	samplers.clearWith([](Sampler &sampler) {
		assert(sampler.sampler != 0);

		glDeleteSamplers(1, &sampler.sampler);
		sampler.sampler = 0;
	} );

	glBindVertexArray(0);
	glDeleteVertexArrays(1, &vao);

	SDL_GL_DeleteContext(context);
	SDL_DestroyWindow(window);

	SDL_Quit();
}


bool Renderer::isRenderTargetFormatSupported(Format format, bool /* linearSamplingRequired*/ ) const {
	GLenum target         = GL_TEXTURE_2D;
	GLenum internalFormat = glTexFormat(format);
	int params            = 0;

	// GLES does not support these queries, answer true and hope for the best
	if (impl->gles) {
		LOG("isRenderTargetFormatSupported {} true because GLES", magic_enum::enum_name(format).data());
		return true;
	}

	glGetInternalformativ(target, internalFormat, GL_INTERNALFORMAT_SUPPORTED, sizeof(int), &params);
	if (params == GL_FALSE) {
		LOG("isRenderTargetFormatSupported {} internal format not supported", magic_enum::enum_name(format).data());
		return false;
	}

	params = 0;
	glGetInternalformativ(target, internalFormat, GL_FRAMEBUFFER_RENDERABLE, sizeof(int), &params);
	if (params != GL_FULL_SUPPORT) {
		LOG("isRenderTargetFormatSupported {} no full support for render", magic_enum::enum_name(format).data());
		return false;
	}

	GLenum renderable = isDepthFormat(format) ? GL_DEPTH_RENDERABLE : GL_COLOR_RENDERABLE;

	params = 0;
	glGetInternalformativ(target, internalFormat, renderable, sizeof(int), &params);
	if (params == GL_FALSE) {
		LOG("isRenderTargetFormatSupported {} not renderable", magic_enum::enum_name(format).data());
		return false;
	}

	return true;
}


BufferHandle Renderer::createBuffer(BufferUsageSet usage, uint32_t size, const void *contents) {
	assert(usage.any());
	assert(size != 0);
	assert(contents != nullptr);

	Buffer buffer;
	glGenBuffers(1, &buffer.buffer);
	GLenum target = bufferTarget(usage);
	glBindBuffer(target, buffer.buffer);
	glBufferData(target, size, contents, GL_STATIC_DRAW);
	buffer.ringBufferAlloc = false;
	buffer.offset          = 0;
	buffer.size            = size;
	buffer.usage           = usage;

	return impl->buffers.add(std::move(buffer));
}


BufferHandle Renderer::createEphemeralBuffer(BufferUsageSet usage, uint32_t size, const void *contents) {
	assert(usage.any());
	assert(size != 0);
	assert(contents != nullptr);

	GLenum target = bufferTarget(usage);
	LOG_TODO("use appropriate alignment based on usage")

	Buffer buffer;
	buffer.size            = size;
	buffer.usage           = usage;

	switch (impl->bufferStrategy) {
	case BufferStrategy::RingBuffer: {
		unsigned int beginPtr = impl->ringBufferAllocate(size, std::max(impl->uboAlign, impl->ssboAlign));
		glBindBuffer(target, impl->ringBuffer);
		glBufferSubData(target, beginPtr, size, contents);
		buffer.buffer          = impl->ringBuffer;
		buffer.ringBufferAlloc = true;
		buffer.offset          = beginPtr;

	} break;

	case BufferStrategy::MappedBuffer: {
		unsigned int beginPtr = impl->ringBufferAllocate(size, std::max(impl->uboAlign, impl->ssboAlign));
		memcpy(impl->persistentMapping + beginPtr, contents, size);
		buffer.buffer          = impl->ringBuffer;
		buffer.ringBufferAlloc = true;
		buffer.offset          = beginPtr;

	} break;

	case BufferStrategy::Individual: {
		glGenBuffers(1, &buffer.buffer);
		glBindBuffer(target, buffer.buffer);
		glBufferData(target, size, contents, GL_DYNAMIC_DRAW);
		buffer.ringBufferAlloc = false;
		buffer.offset          = 0;
	} break;
	}

	auto handle = impl->buffers.add(std::move(buffer));

	// move the the owning handle and return a non-owning copy
	BufferHandle result = handle;
	impl->frames.at(impl->currentFrameIdx).ephemeralBuffers.push_back(std::move(handle));

	return result;
}


VertexShaderHandle RendererImpl::createVertexShader(const std::string &name, const std::string &entryPoint, const ShaderMacros &macros, ShaderLanguage shaderLanguage) {
	std::vector<uint32_t> spirv = compileSpirv(name, entryPoint, shaderLanguage, macros, ShaderStage::Vertex);

	VertexShader v;
	v.name      = name;
	v.spirv     = std::move(spirv);
	v.macros    = macros;

	return vertexShaders.add(std::move(v));
}


FragmentShaderHandle RendererImpl::createFragmentShader(const std::string &name, const std::string &entryPoint, const ShaderMacros &macros, ShaderLanguage shaderLanguage) {
	std::vector<uint32_t> spirv = compileSpirv(name, entryPoint, shaderLanguage, macros, ShaderStage::Fragment);

	FragmentShader f;
	f.name      = name;
	f.spirv     = std::move(spirv);

	return fragmentShaders.add(std::move(f));
}


struct ResourceInfo {
	DescriptorType  type;
	uint32_t        glIndex;


	ResourceInfo(DescriptorType type_, uint32_t glIndex_)
	: type(type_)
	, glIndex(glIndex_)
	{
	}


	ResourceInfo(const ResourceInfo &)            = default;
	ResourceInfo(ResourceInfo &&) noexcept        = default;


	ResourceInfo &operator=(const ResourceInfo &) = default;
	ResourceInfo &operator=(ResourceInfo &&) noexcept = default;

	~ResourceInfo() {}
};


using ResourceMap = HashMap<DSIndex, ResourceInfo>;


static void processShaderResources(ShaderResources &shaderResources, const ResourceMap& dsResources, spirv_cross::CompilerGLSL &glsl) {
	shaderResources.uboSizes.resize(shaderResources.ubos.size(), 0);

	LOG_TODO("only in debug mode")
	HashSet<DSIndex> bindings;

	spirv_cross::VariableID dummySampler = glsl.build_dummy_sampler_for_combined_images();
	if (dummySampler) {
		LOG("Shader needs dummy sampler (id {})", static_cast<uint32_t>(dummySampler));
	}

	auto spvResources = glsl.get_shader_resources();

	for (const auto &ubo : spvResources.uniform_buffers) {
		DSIndex idx;
		idx.set     = glsl.get_decoration(ubo.id, spv::DecorationDescriptorSet);
		idx.binding = glsl.get_decoration(ubo.id, spv::DecorationBinding);

		// must be the first time we find this (set, binding) combination
		// if not, there's a bug in the shader
		auto b = bindings.insert(idx);
		if (!b.second) {
			THROW_ERROR("Duplicate UBO binding ({}, {})", idx.set, idx.binding)
		}

		auto it = dsResources.find(idx);
		if (it == dsResources.end()) {
			THROW_ERROR("UBO ({}, {}) not in descriptor sets", idx.set, idx.binding)
		}

		assert(it->second.type == DescriptorType::UniformBuffer);
		unsigned int openglIDX = it->second.glIndex;
		assert(openglIDX < shaderResources.ubos.size());
		assert(shaderResources.ubos[openglIDX] == idx);

		uint32_t maxOffset = 0;
		LOG("UBO {} index {} ranges:", static_cast<uint32_t>(ubo.id), openglIDX);
		for (auto r : glsl.get_active_buffer_ranges(ubo.id)) {
			LOG("  {}:  {}  {}", r.index, r.offset, r.range);
			maxOffset = std::max(maxOffset, static_cast<uint32_t>(r.offset + r.range));
		}
		LOG(" max offset: {}", maxOffset);
		shaderResources.uboSizes[openglIDX] = maxOffset;

		// opengl doesn't like set decorations, strip them
		glsl.unset_decoration(ubo.id, spv::DecorationDescriptorSet);
		glsl.set_decoration(ubo.id, spv::DecorationBinding, openglIDX);
	}

	for (const auto &ssbo : spvResources.storage_buffers) {
		DSIndex idx;
		idx.set     = glsl.get_decoration(ssbo.id, spv::DecorationDescriptorSet);
		idx.binding = glsl.get_decoration(ssbo.id, spv::DecorationBinding);

		// must be the first time we find this (set, binding) combination
		// if not, there's a bug in the shader
		auto b = bindings.insert(idx);
		if (!b.second) {
			THROW_ERROR("Duplicate SSBO binding ({}, {})", idx.set, idx.binding)
		}

		auto it = dsResources.find(idx);
		if (it == dsResources.end()) {
			THROW_ERROR("SSBO ({}, {}) not in descriptor sets", idx.set, idx.binding)
		}

		assert(it->second.type == DescriptorType::StorageBuffer);
		unsigned int openglIDX = it->second.glIndex;
		assert(openglIDX < shaderResources.ssbos.size());
		assert(shaderResources.ssbos[openglIDX] == idx);

		spirv_cross::Bitset mask = glsl.get_buffer_block_flags(ssbo.id);
		bool writable = !mask.get(spv::DecorationNonWritable);
		if (writable) {
			LOG_TODO("implement writable SSBOs")
		}

		// opengl doesn't like set decorations, strip them
		glsl.unset_decoration(ssbo.id, spv::DecorationDescriptorSet);
		glsl.set_decoration(ssbo.id, spv::DecorationBinding, openglIDX);
	}

	for (const auto &s : spvResources.sampled_images) {
		DSIndex idx;
		idx.set     = glsl.get_decoration(s.id, spv::DecorationDescriptorSet);
		idx.binding = glsl.get_decoration(s.id, spv::DecorationBinding);

		// must be the first time we find this (set, binding) combination
		// if not, there's a bug in the shader
		auto b = bindings.insert(idx);
		if (!b.second) {
			THROW_ERROR("Duplicate image binding ({}, {})", idx.set, idx.binding)
		}

		auto it = dsResources.find(idx);
		if (it == dsResources.end()) {
			THROW_ERROR("Sampled image ({}, {}) not in descriptor sets", idx.set, idx.binding)
		}

		assert(it->second.type == DescriptorType::CombinedSampler);
		unsigned int openglIDX = it->second.glIndex;
		assert(openglIDX < shaderResources.textures.size());
		assert(openglIDX < shaderResources.samplers.size());
		assert(shaderResources.textures[openglIDX] == idx);
		assert(shaderResources.samplers[openglIDX] == idx);

		// opengl doesn't like set decorations, strip them
		glsl.unset_decoration(s.id, spv::DecorationDescriptorSet);
		glsl.set_decoration(s.id, spv::DecorationBinding, openglIDX);
	}

	for (const auto &s : spvResources.storage_images) {
		DSIndex idx;
		idx.set     = glsl.get_decoration(s.id, spv::DecorationDescriptorSet);
		idx.binding = glsl.get_decoration(s.id, spv::DecorationBinding);

		// must be the first time we find this (set, binding) combination
		// if not, there's a bug in the shader
		auto b = bindings.insert(idx);
		if (!b.second) {
			THROW_ERROR("Duplicate storage image binding ({}, {})", idx.set, idx.binding)
		}

		auto it = dsResources.find(idx);
		if (it == dsResources.end()) {
			THROW_ERROR("Storage image ({}, {}) not in descriptor sets", idx.set, idx.binding)
		}

		spirv_cross::Bitset mask = glsl.get_decoration_bitset(s.id);
		bool readable = !mask.get(spv::DecorationNonReadable);
		bool writable = !mask.get(spv::DecorationNonWritable);
		if (readable) {
			LOG_TODO("implement storage image reads and read/writes")
		}

		if (!writable) {
			THROW_ERROR("storage image unsupported mode")
		}

		assert(it->second.type == DescriptorType::StorageImageWrite);
		unsigned int openglIDX = it->second.glIndex;
		assert(openglIDX < shaderResources.storageImages.size());
		assert(shaderResources.storageImages[openglIDX] == idx);

		// opengl doesn't like set decorations, strip them
		glsl.unset_decoration(s.id, spv::DecorationDescriptorSet);
		glsl.set_decoration(s.id, spv::DecorationBinding, openglIDX);
	}

	// build combined image samplers
	LOG_TODO("need to store this info")
	glsl.build_combined_image_samplers();

	DSIndex realSampler;
	if (dummySampler) {
		// if we have a dummy sampler we need to find a real sampler to assign
		// otherwise rebindDescriptors breaks because it sees a combined image sampler in the shader
		// but no sampled or combined image sampler in the descriptor set
		// if we just skip it,  our invariant that ShaderResources samplers and textures match will break
		bool found = false;
		for (const spirv_cross::CombinedImageSampler &c : glsl.get_combined_image_samplers()) {
			if (c.sampler_id != dummySampler) {
				realSampler.set     = glsl.get_decoration(c.sampler_id, spv::DecorationDescriptorSet);
				realSampler.binding = glsl.get_decoration(c.sampler_id, spv::DecorationBinding);
				found = true;
				break;
			}
		}

		if (!found) {
			THROW_ERROR("Shader uses dummy sampler but contains no real sampler to use for it")
		}
	}

	for (const spirv_cross::CombinedImageSampler &c : glsl.get_combined_image_samplers()) {
		assert(shaderResources.textures.size() == shaderResources.samplers.size());
		unsigned int openglIDX = shaderResources.textures.size();

		DSIndex idx;
		idx.set     = glsl.get_decoration(c.image_id, spv::DecorationDescriptorSet);
		idx.binding = glsl.get_decoration(c.image_id, spv::DecorationBinding);
		shaderResources.textures.push_back(idx);

		if (dummySampler && c.sampler_id == dummySampler) {
			shaderResources.samplers.push_back(realSampler);
		} else {
			idx.set     = glsl.get_decoration(c.sampler_id, spv::DecorationDescriptorSet);
			idx.binding = glsl.get_decoration(c.sampler_id, spv::DecorationBinding);
			shaderResources.samplers.push_back(idx);
		}

		// don't clear the set decoration because other combined samplers might need it
		glsl.set_decoration(c.combined_id, spv::DecorationBinding, openglIDX);
	}

	// now clear the set decorations
	for (const spirv_cross::CombinedImageSampler &c : glsl.get_combined_image_samplers()) {
		glsl.unset_decoration(c.image_id,   spv::DecorationDescriptorSet);
		glsl.unset_decoration(c.image_id,   spv::DecorationBinding);
		glsl.unset_decoration(c.sampler_id, spv::DecorationDescriptorSet);
		glsl.unset_decoration(c.sampler_id, spv::DecorationBinding);
	}
}


ComputePipelineHandle Renderer::createComputePipeline(const ComputePipelineDesc &desc) {
	assert(impl->features.computeShader);
	assert(!desc.computeShaderName.empty());
	assert(!desc.name_.empty());

	std::vector<uint32_t> spirv = impl->compileSpirv(desc.computeShaderName, desc.entryPoint_, desc.shaderLanguage_, desc.shaderMacros_, ShaderStage::Compute);

	// construct map of descriptor set resources
	ResourceMap      dsResources;
	ShaderResources  shaderResources;

	bool endReached DEBUG_ASSERTED = false;
	for (unsigned int i = 0; i < MAX_DESCRIPTOR_SETS; i++) {
		if (desc.descriptorSetLayouts[i]) {
			assert(!endReached);
		} else {
			// all non-null descriptor set layouts must be first, followed by only nulls
#ifdef NDEBUG

			break;

#else  // DEBUG

			endReached = true;
			continue;

#endif  // DEBUG
		}

		const auto &layoutDesc = impl->dsLayouts.get(desc.descriptorSetLayouts[i]).descriptors;
		for (unsigned int binding = 0; binding < layoutDesc.size(); binding++) {
			DSIndex idx;
			idx.set     = i;
			idx.binding = binding;
			uint32_t glIndex = 0xFFFFFFFFU;

			auto type = layoutDesc.at(binding).type;
			switch (type) {
			case DescriptorType::UniformBuffer:
				glIndex = shaderResources.ubos.size();
				shaderResources.ubos.push_back(idx);
				break;

			case DescriptorType::StorageBuffer:
				glIndex = shaderResources.ssbos.size();
				shaderResources.ssbos.push_back(idx);
				break;

			case DescriptorType::Sampler:
			case DescriptorType::Texture:
				// gets assigned later after spirv-cross has built combined samplers
				break;

			case DescriptorType::CombinedSampler:
				glIndex         = shaderResources.textures.size();
				assert(glIndex == shaderResources.samplers.size());

				shaderResources.textures.push_back(idx);
				shaderResources.samplers.push_back(idx);
				break;

			case DescriptorType::StorageImageWrite:
				glIndex = shaderResources.storageImages.size();
				shaderResources.storageImages.push_back(idx);
				break;

			case DescriptorType::End:
				assert(false);
				break;
			}

			dsResources.emplace(idx, ResourceInfo(type, glIndex));
		}
	}

	GLuint computeShader = 0;
	{
		spirv_cross::CompilerGLSL::Options glslOptions;
		glslOptions.vertex.fixup_clipspace               = true;
		glslOptions.vertex.support_nonzero_base_instance = false;
		glslOptions.version = impl->glslVersion;
		if (impl->gles) {
			glslOptions.es      = true;
			// WebGL requires initialized variables
			glslOptions.force_zero_initialized_variables = true;
		}

		spirv_cross::CompilerGLSL glslComp(spirv);
		glslComp.set_common_options(glslOptions);
		processShaderResources(shaderResources, dsResources, glslComp);

		computeShader = impl->createShader(GL_COMPUTE_SHADER, desc.computeShaderName, desc.shaderMacros_, glslComp);
	}

	GLuint program = glCreateProgram();

	glAttachShader(program, computeShader);
	glLinkProgram(program);
	glDeleteShader(computeShader);

	GLint status = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &status);
	if (status != GL_TRUE) {
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &status);
		std::vector<char> infoLog(status + 1, '\0');
		LOG_TODO("better logging")
		glGetProgramInfoLog(program, status, nullptr, &infoLog[0]);
		LOG("info log: {}", &infoLog[0]);
		logFlush();
		THROW_ERROR("shader link failed")
	}
	glUseProgram(program);

	ComputePipeline pipeline;
	pipeline.shader    = program;
	pipeline.resources = std::move(shaderResources);

	if (impl->tracing) {
		glObjectLabel(GL_PROGRAM, program, desc.name_.size(), desc.name_.c_str());
	}

	return impl->computePipelines.add(std::move(pipeline));
}


GraphicsPipelineHandle Renderer::createGraphicsPipeline(const GraphicsPipelineDesc &desc) {
	assert(!desc.vertexShaderName.empty());
	assert(!desc.fragmentShaderName.empty());
	assert(desc.renderPass_);
	assert(!desc.name_.empty());

#ifndef NDEBUG
	const auto &rp = impl->renderPasses.get(desc.renderPass_);
	assert(desc.numSamples_ == rp.desc.numSamples_);
#endif //  NDEBUG

	const auto &v = impl->vertexShaders.get(impl->createVertexShader(desc.vertexShaderName, desc.vertexShaderEntryPoint, desc.shaderMacros_, desc.shaderLanguage_));
	const auto &f = impl->fragmentShaders.get(impl->createFragmentShader(desc.fragmentShaderName, desc.fragmentShaderEntryPoint, desc.shaderMacros_, desc.shaderLanguage_));

	// construct map of descriptor set resources
	ResourceMap      dsResources;
	ShaderResources  shaderResources;

	bool endReached DEBUG_ASSERTED = false;
	for (unsigned int i = 0; i < MAX_DESCRIPTOR_SETS; i++) {
		if (desc.descriptorSetLayouts[i]) {
			assert(!endReached);
		} else {
			// all non-null descriptor set layouts must be first, followed by only nulls
#ifdef NDEBUG

			break;

#else  // DEBUG

			endReached = true;
			continue;

#endif  // DEBUG
		}

		const auto &layoutDesc = impl->dsLayouts.get(desc.descriptorSetLayouts[i]).descriptors;
		for (unsigned int binding = 0; binding < layoutDesc.size(); binding++) {
			DSIndex idx;
			idx.set     = i;
			idx.binding = binding;
			uint32_t glIndex = 0xFFFFFFFFU;

			auto type = layoutDesc.at(binding).type;
			switch (type) {
			case DescriptorType::UniformBuffer:
				glIndex = shaderResources.ubos.size();
				shaderResources.ubos.push_back(idx);
				break;

			case DescriptorType::StorageBuffer:
				glIndex = shaderResources.ssbos.size();
				shaderResources.ssbos.push_back(idx);
				break;

			case DescriptorType::Sampler:
			case DescriptorType::Texture:
				// gets assigned later after spirv-cross has built combined samplers
				break;

			case DescriptorType::CombinedSampler:
				glIndex         = shaderResources.textures.size();
				assert(glIndex == shaderResources.samplers.size());

				shaderResources.textures.push_back(idx);
				shaderResources.samplers.push_back(idx);
				break;

			case DescriptorType::StorageImageWrite:
				glIndex = shaderResources.storageImages.size();
				shaderResources.storageImages.push_back(idx);
				break;

			case DescriptorType::End:
				assert(false);
				break;
			}

			dsResources.emplace(idx, ResourceInfo(type, glIndex));
		}
	}

	GLuint vertexShader = 0;
	GLuint fragmentShader = 0;
	{
		spirv_cross::CompilerGLSL::Options glslOptions;
		glslOptions.vertex.fixup_clipspace               = true;
		glslOptions.vertex.support_nonzero_base_instance = false;
		glslOptions.version = impl->glslVersion;
		if (impl->gles) {
			glslOptions.es      = true;
			// WebGL requires initialized variables
			glslOptions.force_zero_initialized_variables = true;
		}

		spirv_cross::CompilerGLSL glslVert(v.spirv);
		glslVert.set_common_options(glslOptions);
		processShaderResources(shaderResources, dsResources, glslVert);

		spirv_cross::CompilerGLSL glslFrag(f.spirv);
		glslFrag.set_common_options(glslOptions);
		processShaderResources(shaderResources, dsResources, glslFrag);

		vertexShader = impl->createShader(GL_VERTEX_SHADER, v.name, v.macros, glslVert);
		fragmentShader = impl->createShader(GL_FRAGMENT_SHADER, f.name, f.macros, glslFrag);
	}

	LOG_TODO("cache shaders")
	GLuint program = glCreateProgram();

	glAttachShader(program, vertexShader);
	glAttachShader(program, fragmentShader);
	glLinkProgram(program);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	GLint status = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &status);
	if (status != GL_TRUE) {
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &status);
		std::vector<char> infoLog(status + 1, '\0');
		LOG_TODO("better logging")
		glGetProgramInfoLog(program, status, nullptr, &infoLog[0]);
		LOG("info log: {}", &infoLog[0]);
		logFlush();
		THROW_ERROR("shader link failed")
	}
	glUseProgram(program);

	GraphicsPipeline pipeline;
	pipeline.desc      = desc;
	pipeline.shader    = program;
	pipeline.srcBlend  = blendFunc(desc.sourceBlend_);
	pipeline.destBlend = blendFunc(desc.destinationBlend_);
	pipeline.resources = std::move(shaderResources);

	if (impl->tracing) {
		glObjectLabel(GL_PROGRAM, program, desc.name_.size(), desc.name_.c_str());
	}

	return impl->graphicsPipelines.add(std::move(pipeline));
}


static const GLenum drawBuffers[MAX_COLOR_RENDERTARGETS] = {
	  GL_COLOR_ATTACHMENT0
	, GL_COLOR_ATTACHMENT1
};


FramebufferHandle Renderer::createFramebuffer(const FramebufferDesc &desc) {
	assert(!desc.name_.empty());
	assert(desc.renderPass_);

#ifndef NDEBUG
	const auto &renderPass = impl->renderPasses.get(desc.renderPass_);
#endif  // NDEBUG

	Framebuffer fb;
	fb.desc = desc;
	glGenFramebuffers(1, &fb.fbo);
	glBindFramebuffer(GL_FRAMEBUFFER, fb.fbo);

	unsigned int width = 0, height DEBUG_ASSERTED = 0;

	unsigned int numColorAttachments = 0;
	for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
		if (!desc.colors_[i]) {
			fb.colorFormats[i] = Format::Invalid;
			continue;
		}
		numColorAttachments++;

		const auto &colorRT = impl->renderTargets.get(desc.colors_[i]);

		if (width == 0) {
			assert(height == 0);
			width  = colorRT.width;
			height = colorRT.height;
		} else {
			assert(width  == colorRT.width);
			assert(height == colorRT.height);
		}

		assert(colorRT.width  > 0);
		assert(colorRT.height > 0);
		assert(colorRT.numSamples > 0);
		assert(colorRT.numSamples <= static_cast<unsigned int>(impl->glValues[GL_MAX_COLOR_TEXTURE_SAMPLES]));
		assert(colorRT.numSamples == renderPass.desc.numSamples_);
		assert(colorRT.texture);
		assert(colorRT.format == renderPass.desc.colorRTs_[i].format);
		fb.colorFormats[i] = colorRT.format;
		fb.renderPass = desc.renderPass_;
		fb.numSamples = colorRT.numSamples;
		if (issRGBFormat(colorRT.format)) {
			fb.sRGB   = true;
		}
		fb.width      = colorRT.width;
		fb.height     = colorRT.height;

		const auto &colorRTtex = impl->textures.get(colorRT.texture);
		assert(colorRTtex.renderTarget);
		assert(colorRTtex.tex != 0);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, colorRTtex.target, colorRTtex.tex, 0);
	}

	glDrawBuffers(numColorAttachments, drawBuffers);

	if (desc.depthStencil_) {
		const auto &depthRT = impl->renderTargets.get(desc.depthStencil_);
		assert(depthRT.format == renderPass.desc.depthStencil_.format);
		assert(depthRT.width  == width);
		assert(depthRT.height == height);
		assert(depthRT.texture);
		assert(depthRT.numSamples > 0);
		assert(depthRT.numSamples <= static_cast<unsigned int>(impl->glValues[GL_MAX_DEPTH_TEXTURE_SAMPLES]));
		assert(depthRT.numSamples == renderPass.desc.numSamples_);

		const auto &depthRTtex = impl->textures.get(depthRT.texture);
		assert(depthRTtex.renderTarget);
		assert(depthRTtex.tex != 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depthRTtex.target, depthRTtex.tex, 0);
		fb.depthStencilFormat = depthRT.format;
	} else {
		assert(renderPass.desc.depthStencil_.format == Format::Invalid);
	}

	assert(impl->isRenderPassCompatible(renderPass, fb));

	GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	if (status != GL_FRAMEBUFFER_COMPLETE) {
		THROW_ERROR("Framebuffer \"{}\" is not complete: {:#04x}", desc.name_, status)
	}

	if (impl->tracing) {
		glObjectLabel(GL_FRAMEBUFFER, fb.fbo, desc.name_.size(), desc.name_.c_str());
	}

	return impl->framebuffers.add(std::move(fb));
}


RenderPassHandle Renderer::createRenderPass(const RenderPassDesc &desc) {
	assert(!desc.name_.empty());

	GLbitfield clearMask = 0;
	switch (desc.depthStencil_.passBegin) {
	case PassBegin::DontCare:
		// this could go either way
		clearMask |= GL_DEPTH_BUFFER_BIT;
		break;

	case PassBegin::Keep:
		// nothing
		break;

	case PassBegin::Clear:
		clearMask |= GL_DEPTH_BUFFER_BIT;
		break;

	}

	RenderPass pass;
	pass.desc = desc;
	for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
		switch (desc.colorRTs_[i].passBegin) {
		case PassBegin::DontCare:
			assert(desc.colorRTs_[i].initialLayout == Layout::Undefined);
			break;

		case PassBegin::Keep:
			assert(desc.colorRTs_[i].initialLayout != Layout::Undefined);
			break;

		case PassBegin::Clear:
			assert(desc.colorRTs_[i].initialLayout == Layout::Undefined);
			pass.colorClearValues[i] = desc.colorRTs_[i].clearValue;
			break;

		}
	}
	pass.depthClearValue = desc.depthStencil_.clearValue.x;
	pass.clearMask       = clearMask;

	return impl->renderPasses.add(std::move(pass));
}


RenderTargetHandle Renderer::createRenderTarget(const RenderTargetDesc &desc) {
	assert(desc.width_  > 0);
	assert(desc.height_ > 0);
	assert(desc.format_ != Format::Invalid);
	assert(isPow2(desc.numSamples_));
	assert(!desc.name_.empty());
	assert(desc.usage_.test(TextureUsage::RenderTarget));

	GLuint id = 0;
	GLenum target;
	if (desc.numSamples_ > 1) {
		target = GL_TEXTURE_2D_MULTISAMPLE;
		glGenTextures(1, &id);
		glBindTexture(target, id);
		glTexStorage2DMultisample(target, desc.numSamples_, glTexFormat(desc.format_), desc.width_, desc.height_, true);
	} else {
		target = GL_TEXTURE_2D;
		glGenTextures(1, &id);
		glBindTexture(target, id);
		glTexStorage2D(target, 1, glTexFormat(desc.format_), desc.width_, desc.height_);
	}
	glTexParameteri(target, GL_TEXTURE_MAX_LEVEL, 0);
	if (impl->tracing) {
		glObjectLabel(GL_TEXTURE, id, desc.name_.size(), desc.name_.c_str());
	}

	Texture tex;
	tex.tex           = id;
	tex.width         = desc.width_;
	tex.height        = desc.height_;
	tex.renderTarget  = true;
	tex.target        = target;
	tex.format        = desc.format_;
	tex.usage         = desc.usage_;

	RenderTarget rt;
	rt.width      = desc.width_;
	rt.height     = desc.height_;
	rt.format     = desc.format_;
	rt.numSamples = desc.numSamples_;
	rt.texture    = impl->textures.add(std::move(tex));
	rt.usage      = desc.usage_;

	if (desc.additionalViewFormat_ != Format::Invalid) {
		GLuint viewId = 0;
		glGenTextures(1, &viewId);
		glTextureView(viewId, target, id, glTexFormat(desc.additionalViewFormat_), 0, 1, 0, 1);

		Texture view;
		view.tex          = viewId;
		view.width        = desc.width_;
		view.height       = desc.height_;
		view.renderTarget = true;
		view.target       = target;
		view.format       = desc.additionalViewFormat_;
		view.usage        = desc.usage_;
		rt.additionalView = impl->textures.add(std::move(view));
	}

	return impl->renderTargets.add(std::move(rt));
}


void RendererImpl::createRTHelperFBO(RenderTarget &rt) {
	assert(!rt.helperFBO);

	const auto &texture = textures.get(rt.texture);
	assert(texture.renderTarget);
	assert(texture.width       == rt.width);
	assert(texture.height      == rt.height);
	assert(texture.tex         != 0);
	assert(texture.target      == GL_TEXTURE_2D
	    || texture.target      == GL_TEXTURE_2D_MULTISAMPLE);

	glGenFramebuffers(1, &rt.helperFBO);
	glBindFramebuffer(GL_FRAMEBUFFER, rt.helperFBO);
	assert(rt.helperFBO   != 0);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, texture.target, texture.tex, 0);
	glDrawBuffers(1, drawBuffers);
	GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	if (status != GL_FRAMEBUFFER_COMPLETE) {
		THROW_ERROR("helper FBO for RT is not complete: {:#04x}", status)
	}
}


SamplerHandle Renderer::createSampler(const SamplerDesc &desc) {
	Sampler sampler;
	glGenSamplers(1, &sampler.sampler);

	glSamplerParameteri(sampler.sampler, GL_TEXTURE_MIN_FILTER, (desc.min == FilterMode::Nearest) ? GL_NEAREST: GL_LINEAR);
	glSamplerParameteri(sampler.sampler, GL_TEXTURE_MAG_FILTER, (desc.mag == FilterMode::Nearest) ? GL_NEAREST: GL_LINEAR);
	glSamplerParameteri(sampler.sampler, GL_TEXTURE_WRAP_S,     (desc.wrapMode == WrapMode::Clamp) ? GL_CLAMP_TO_EDGE : GL_REPEAT);
	glSamplerParameteri(sampler.sampler, GL_TEXTURE_WRAP_T,     (desc.wrapMode == WrapMode::Clamp) ? GL_CLAMP_TO_EDGE : GL_REPEAT);

	if (impl->tracing) {
		glObjectLabel(GL_SAMPLER, sampler.sampler, desc.name_.size(), desc.name_.c_str());
	}

	return impl->samplers.add(std::move(sampler));
}


TextureHandle Renderer::createTexture(const TextureDesc &desc) {
	assert(desc.width_   > 0);
	assert(desc.height_  > 0);
	assert(desc.numMips_ > 0);

	// must have some usage
	assert(desc.usage_.any());
	// rendertargets are not created with this
	assert(!desc.usage_.test(TextureUsage::RenderTarget));

	GLuint texture = 0;
	GLenum target = GL_TEXTURE_2D;
	glGenTextures(1, &texture);
	glBindTexture(target, texture);
	glTexStorage2D(target, 1, glTexFormat(desc.format_), desc.width_, desc.height_);
	glTexParameteri(target, GL_TEXTURE_MAX_LEVEL, desc.numMips_ - 1);
	unsigned int w = desc.width_, h = desc.height_;

	for (unsigned int i = 0; i < desc.numMips_; i++) {
		assert(desc.mipData_[i].data != nullptr);
		assert(desc.mipData_[i].size != 0);
		glTexSubImage2D(target, i, 0, 0, w, h, glTexBaseFormat(desc.format_), GL_UNSIGNED_BYTE, desc.mipData_[i].data);

		w = std::max(w / 2, 1u);
		h = std::max(h / 2, 1u);
	}

	Texture tex;
	tex.tex    = texture;
	tex.width  = desc.width_;
	tex.height = desc.height_;
	tex.target = target;
	tex.format = desc.format_;
	tex.usage  = desc.usage_;
	assert(!tex.renderTarget);

	if (impl->tracing) {
		glObjectLabel(GL_TEXTURE, texture, desc.name_.size(), desc.name_.c_str());
	}

	return impl->textures.add(std::move(tex));
}


DSLayoutHandle Renderer::createDescriptorSetLayout(const DescriptorLayout *layout) {
	DescriptorSetLayout dsLayout;

	while (layout->type != DescriptorType::End) {
		dsLayout.descriptors.push_back(*layout);
		layout++;
	}
	assert(layout->offset == 0);

	return impl->dsLayouts.add(std::move(dsLayout));
}


HEDLEY_PURE TextureHandle Renderer::getRenderTargetView(RenderTargetHandle handle, Format f) {
	const auto &rt = impl->renderTargets.get(handle);

	TextureHandle result;
	if (f == rt.format) {
		result = rt.texture;

#ifndef NDEBUG
		const auto &tex = impl->textures.get(result);
		assert(tex.renderTarget);
#endif //  NDEBUG
	} else {
		result = rt.additionalView;

#ifndef NDEBUG
		const auto &tex = impl->textures.get(result);
		assert(tex.renderTarget);
		assert(tex.format == f);
#endif //  NDEBUG
	}

	return result;
}


void Renderer::deleteBuffer(BufferHandle &&handle) {
	impl->buffers.removeWith(std::move(handle), [](struct Buffer &b) {
		assert(b.buffer != 0);
		glDeleteBuffers(1, &b.buffer);
		b.buffer = 0;

		assert(b.size != 0);
		b.size   = 0;

		assert(!b.ringBufferAlloc);
		assert(b.usage.any());
		b.usage.reset();
	} );
}


void Renderer::deleteFramebuffer(FramebufferHandle &&handle) {
	impl->framebuffers.removeWith(std::move(handle), [](Framebuffer &fb) {
		assert(fb.fbo != 0);
		assert(fb.numSamples > 0);
		glDeleteFramebuffers(1, &fb.fbo);
		fb.fbo = 0;
		fb.numSamples = 0;
		fb.desc = FramebufferDesc();
		fb.depthStencilFormat = Format::Invalid;
	} );
}


void Renderer::deleteComputePipeline(ComputePipelineHandle &&handle) {
	impl->computePipelines.removeWith(std::move(handle), [](ComputePipeline &p) {
		assert(p.shader != 0);
		glDeleteProgram(p.shader);
		p.shader = 0;
	} );
}


void Renderer::deleteGraphicsPipeline(GraphicsPipelineHandle &&handle) {
	impl->graphicsPipelines.removeWith(std::move(handle), [](GraphicsPipeline &p) {
		assert(p.shader != 0);
		glDeleteProgram(p.shader);
		p.shader = 0;
	} );
}


void Renderer::deleteRenderPass(RenderPassHandle &&handle) {
	impl->renderPasses.removeWith(std::move(handle), [](RenderPass &) {
	} );
}


void Renderer::deleteRenderTarget(RenderTargetHandle &&handle) {
	impl->renderTargets.removeWith(std::move(handle), [this](RenderTarget &rt) {
		assert(rt.texture);
		assert(rt.numSamples > 0);

		rt.numSamples = 0;
		if (rt.helperFBO != 0) {
			glDeleteFramebuffers(1, &rt.helperFBO);
			rt.helperFBO = 0;
		}

		rt.usage.reset();

		{
			auto &tex = impl->textures.get(rt.texture);
			assert(tex.renderTarget);
			assert(tex.target != GL_NONE);
			tex.renderTarget = false;
			assert(tex.tex != 0);
			glDeleteTextures(1, &tex.tex);
			tex.tex    = 0;
			tex.target = GL_NONE;
			tex.format = Format::Invalid;
			tex.usage.reset();
		}
		impl->textures.remove(std::move(rt.texture));

		if (rt.additionalView) {
			auto &view = impl->textures.get(rt.additionalView);
			assert(view.renderTarget);
			assert(view.target != GL_NONE);
			view.renderTarget = false;
			assert(view.tex != 0);
			glDeleteTextures(1, &view.tex);
			view.tex    = 0;
			view.target = GL_NONE;
			view.format = Format::Invalid;
			view.usage.reset();
			impl->textures.remove(std::move(rt.additionalView));
		}
	} );
}


void Renderer::deleteSampler(SamplerHandle &&handle) {
	impl->samplers.removeWith(std::move(handle), [](Sampler &sampler) {
		assert(sampler.sampler != 0);

		glDeleteSamplers(1, &sampler.sampler);
		sampler.sampler = 0;
	} );
}


void Renderer::deleteTexture(TextureHandle &&handle) {
	impl->textures.removeWith(std::move(handle), [](Texture &tex) {
		assert(!tex.renderTarget);
		assert(tex.tex != 0);
		assert(tex.target != GL_NONE);

		glDeleteTextures(1, &tex.tex);
		tex.tex = 0;
		tex.target = GL_NONE;
		tex.format = Format::Invalid;
		tex.usage.reset();
	} );
}


void Renderer::setSwapchainDesc(const SwapchainDesc &desc) {
	bool changed = false;

	if (impl->swapchainDesc.fullscreen != desc.fullscreen) {
		changed = true;
		if (desc.fullscreen) {
			LOG_TODO("check return val?")
			SDL_SetWindowFullscreen(impl->window, SDL_WINDOW_FULLSCREEN_DESKTOP);
			LOG("Fullscreen");
		} else {
			SDL_SetWindowFullscreen(impl->window, 0);
			LOG("Windowed");
		}
	}

	if (impl->swapchainDesc.vsync != desc.vsync) {
		changed = true;
		int retval = 0;
		switch (desc.vsync) {
		case VSync::LateSwapTear:
			// enable vsync, using late swap tearing if possible
			retval = SDL_GL_SetSwapInterval(-1);
			if (retval == 0) {
				LOG("VSync is on");
			} else {
				break;
			}
			HEDLEY_FALL_THROUGH;

		case VSync::On:
			LOG_TODO("check return val")
			SDL_GL_SetSwapInterval(1);
			LOG("VSync is on");
			break;

		case VSync::Off:
			LOG_TODO("check return val")
			SDL_GL_SetSwapInterval(0);
			LOG("VSync is off");
			break;
		}
	}

	if (impl->swapchainDesc.numFrames != desc.numFrames) {
		changed = true;
	}

	if (impl->swapchainDesc.width     != desc.width) {
		changed = true;
	}

	if (impl->swapchainDesc.height    != desc.height) {
		changed = true;
	}

	if (changed) {
		impl->wantedSwapchain = desc;
		impl->swapchainDirty  = true;
	}
}


glm::uvec2 Renderer::getDrawableSize() const {
	int w = -1, h = -1;
	SDL_GL_GetDrawableSize(impl->window, &w, &h);
	if (w <= 0 || h <= 0) {
		THROW_ERROR("drawable size is negative")
	}

	return glm::uvec2(w, h);
}


void RendererImpl::recreateSwapchain() {
	assert(swapchainDirty);

	int w = -1, h = -1;
	SDL_GL_GetDrawableSize(window, &w, &h);
	if (w <= 0 || h <= 0) {
		THROW_ERROR("drawable size is negative")
	}

	swapchainDesc.width  = w;
	swapchainDesc.height = h;

	unsigned int numImages = wantedSwapchain.numFrames;
	numImages = std::max(numImages, 1U);

	LOG("Want {} images, using {} images", wantedSwapchain.numFrames, numImages);

	swapchainDesc.fullscreen = wantedSwapchain.fullscreen;
	swapchainDesc.numFrames  = numImages;
	swapchainDesc.vsync      = wantedSwapchain.vsync;

	if (frames.size() != numImages) {
		if (numImages < frames.size()) {
			waitForDeviceIdle();

			// decreasing, delete old and resize
			for (unsigned int i = numImages; i < frames.size(); i++) {
				auto &f = frames.at(i);
				assert(!f.outstanding);

				// delete contents of Frame
				deleteFrameInternal(f);
			}
			frames.resize(numImages);
		} else {
			// increasing, resize and initialize new
			frames.resize(numImages);

			LOG_TODO("put some stuff here")
		}
	}

	swapchainDirty = false;
}


void RendererImpl::waitForDeviceIdle() {
	for (unsigned int i = 0; i < frames.size(); i++) {
		const auto &f = frames.at(i);
		if (f.outstanding) {
			// try to wait
			waitForFrame(i);
			assert(!f.outstanding);
		}
	}
}


void Renderer::beginFrame() {
#ifndef NDEBUG
	assert(!impl->inFrame);
#endif //  NDEBUG

	if (impl->swapchainDirty) {
		impl->recreateSwapchain();
		assert(!impl->swapchainDirty);
	}

	impl->currentFrameIdx        = impl->frameNum % impl->frames.size();
	assert(impl->currentFrameIdx < impl->frames.size());
	const auto &frame            = impl->frames.at(impl->currentFrameIdx);

	// frames are a ringbuffer
	// if the frame we want to reuse is still pending on the GPU, wait for it
	if (frame.outstanding) {
		impl->waitForFrame(impl->currentFrameIdx);
	}
	assert(!frame.outstanding);

#ifndef NDEBUG

	impl->inFrame       = true;
	impl->inRenderPass  = false;
	impl->pipelineUsed  = true;

#endif //  NDEBUG

	impl->currentPipeline = std::nullopt;
	impl->descriptors.clear();

	LOG_TODO("reset all relevant state in case some 3rd-party program fucked them up")
	glDisable(GL_SCISSOR_TEST);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glDepthMask(GL_TRUE);

#ifndef __EMSCRIPTEN__

	// webgl does not support this capability
	if (impl->features.sRGBFramebuffer) {
		glEnable(GL_FRAMEBUFFER_SRGB);
	} else {
		glDisable(GL_FRAMEBUFFER_SRGB);
	}
#endif  //  __EMSCRIPTEN__

	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	LOG_TODO("only clear depth/stencil if we have it")
	LOG_TODO("set color/etc write masks if necessary")
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}


void Renderer::presentFrame(RenderTargetHandle image, LayoutUsage /* layoutUsage */) {
#ifndef NDEBUG
	assert(impl->inFrame);
	impl->inFrame = false;

	assert(impl->activeDebugGroups == 0);
#endif //  NDEBUG

	auto &rt = impl->renderTargets.get(image);
	assert(rt.currentLayout == Layout::TransferSrc);

	unsigned int width  = rt.width;
	unsigned int height = rt.height;

	LOG_TODO("only disable scissor if enabled")
	glDisable(GL_SCISSOR_TEST);

#ifndef __EMSCRIPTEN__

	// webgl does not support this capability
	if (impl->features.sRGBFramebuffer) {
		glEnable(GL_FRAMEBUFFER_SRGB);
	} else {
		glDisable(GL_FRAMEBUFFER_SRGB);
	}

#endif  //  __EMSCRIPTEN__

	LOG_TODO("necessary? should do linear blit?")
	assert(width  == impl->swapchainDesc.width);
	assert(height == impl->swapchainDesc.height);

	assert(width > 0);
	assert(height > 0);

	if (rt.helperFBO == 0) {
		impl->createRTHelperFBO(rt);
	}
	assert(rt.helperFBO != 0);

	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, rt.helperFBO);
	glBlitFramebuffer(0, 0, width, height
	                , 0, 0, width, height
	                , GL_COLOR_BUFFER_BIT, GL_NEAREST);

	auto &frame = impl->frames.at(impl->currentFrameIdx);

	SDL_GL_SwapWindow(impl->window);

	frame.fence        = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
	frame.usedRingBufPtr = impl->ringBufPtr;
	frame.outstanding  = true;
	frame.lastFrameNum = impl->frameNum;

	impl->frameNum++;
}


void RendererImpl::waitForFrame(unsigned int frameIdx) {
	assert(frameIdx < frames.size());

	Frame &frame = frames.at(frameIdx);
	assert(frame.outstanding);

	// wait for the fence
	assert(frame.fence);
	GLenum result = glClientWaitSync(frame.fence, GL_SYNC_FLUSH_COMMANDS_BIT, frameTimeoutNanos);
	switch (result) {
	case GL_ALREADY_SIGNALED:
	case GL_CONDITION_SATISFIED:
		// nothing
		break;

	default:
		LOG_TODO("do something better")
		THROW_ERROR("glClientWaitSync failed: {:#04x}", result)
	}

	glDeleteSync(frame.fence);
	frame.fence = nullptr;

	for (auto &handle : frame.ephemeralBuffers) {
		Buffer &buffer = buffers.get(handle);
		if (buffer.ringBufferAlloc) {
			buffer.buffer          = 0;
			buffer.ringBufferAlloc = false;
		} else {
			glDeleteBuffers(1, &buffer.buffer);
			buffer.buffer = 0;
		}

		assert(buffer.size   >  0);
		buffer.size = 0;
		buffer.offset = 0;
		assert(buffer.usage.any());
		buffer.usage.reset();

		buffers.remove(std::move(handle));
	}
	frame.ephemeralBuffers.clear();

	for (auto &cb : frame.doneCallbacks) {
		cb();
	}
	frame.doneCallbacks.clear();

	frame.outstanding = false;
	lastSyncedFrame = std::max(lastSyncedFrame, frame.lastFrameNum);
	lastSyncedRingBufPtr = std::max(lastSyncedRingBufPtr, frame.usedRingBufPtr);
}


void RendererImpl::deleteFrameInternal(Frame &f DEBUG_ASSERTED) {  // cppcheck-suppress[functionStatic,constParameterReference] [kept consistent with VulkanRenderer]
	assert(!f.outstanding);
}


void Renderer::beginRenderPass(RenderPassHandle rpHandle, FramebufferHandle fbHandle) {
#ifndef NDEBUG
	assert(impl->inFrame);
	assert(!impl->inRenderPass);
	impl->inRenderPass  = true;
#endif //  NDEBUG

	assert(fbHandle);
	const auto &fb = impl->framebuffers.get(fbHandle);
	assert(fb.fbo != 0);

	assert(rpHandle);
	const auto &rp = impl->renderPasses.get(rpHandle);

	// make sure renderpass and framebuffer match
	// OpenGL doesn't care but Vulkan does
	assert(fb.renderPass == rpHandle || impl->isRenderPassCompatible(rp, fb));

	assert(fb.fbo != 0);
	assert(fb.width > 0);
	assert(fb.height > 0);

	glBindFramebuffer(GL_FRAMEBUFFER, fb.fbo);

#ifndef __EMSCRIPTEN__

	// webgl does not support this capability
	if (fb.sRGB) {
		glEnable(GL_FRAMEBUFFER_SRGB);
	} else {
		glDisable(GL_FRAMEBUFFER_SRGB);
	}

#endif  //  __EMSCRIPTEN__

	if (!impl->gles) {
		if (fb.numSamples > 1) {
			glEnable(GL_MULTISAMPLE);
		} else {
			glDisable(GL_MULTISAMPLE);
		}
	}

	for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
		if (rp.desc.colorRTs_[i].passBegin == PassBegin::Clear) {
			glClearBufferfv(GL_COLOR, i, glm::value_ptr(rp.desc.colorRTs_[i].clearValue));
		}

	}

	if (rp.clearMask) {
		LOG_TODO("stencil")
		if ((rp.clearMask & GL_DEPTH_BUFFER_BIT) != 0) {
			glClearBufferfv(GL_DEPTH, 0, &rp.depthClearValue);
		}
	}

	impl->currentRenderPass  = rpHandle;
	impl->currentFramebuffer = fbHandle;
	impl->currentPipeline    = std::nullopt;
}


void Renderer::endRenderPass() {
#ifndef NDEBUG
	assert(impl->inFrame);
	assert(impl->inRenderPass);
	impl->inRenderPass = false;
#endif  // NDEBUG

	assert(impl->currentFramebuffer);

	const auto &pass = impl->renderPasses.get(impl->currentRenderPass);
	const auto &fb   = impl->framebuffers.get(impl->currentFramebuffer);

	LOG_TODO("track depthstencil layout too")
	for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
		if (fb.desc.colors_[i]) {
			auto &rt = impl->renderTargets.get(fb.desc.colors_[i]);
			rt.currentLayout = pass.desc.colorRTs_[i].finalLayout;
		}
	}

	impl->currentFramebuffer.reset();
	impl->currentRenderPass.reset();
}


void Renderer::layoutTransition(RenderTargetHandle image, Layout src DEBUG_ASSERTED, Layout dest) {
	assert(image);
	assert(dest != Layout::Undefined);
	assert(src != dest);

	auto &rt = impl->renderTargets.get(image);
	assert(src == Layout::Undefined || rt.currentLayout == src);
	rt.currentLayout = dest;
}


void Renderer::setViewport(unsigned int x, unsigned int y, unsigned int width, unsigned int height) {
	assert(impl->inFrame);
	glViewport(x, y, width, height);
}


void Renderer::setScissorRect(unsigned int x, unsigned int y, unsigned int width, unsigned int height) {
#ifndef NDEBUG
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));
	const auto &p = impl->graphicsPipelines.get(std::get<GraphicsPipelineHandle>(impl->currentPipeline));
	assert(p.desc.scissorTest_);
	impl->scissorSet = true;
#endif  // NDEBUG

	// flip y from Vulkan convention to OpenGL convention
	LOG_TODO("should use current FB height")
	glScissor(x, impl->swapchainDesc.height - (y + height), width, height);
}


void Renderer::bindComputePipeline(ComputePipelineHandle pipeline) {
#ifndef NDEBUG
	assert(impl->features.computeShader);
	assert(impl->inFrame);
	assert(pipeline);
	assert(!impl->inRenderPass);
	assert(impl->pipelineUsed);
	impl->pipelineUsed  = false;
	impl->scissorSet    = false;
#endif  // NDEBUG

	impl->descriptorSetsDirty = true;
	impl->currentPipeline = pipeline;
	const auto &c = impl->computePipelines.get(pipeline);

	glUseProgram(c.shader);
}


void Renderer::bindGraphicsPipeline(GraphicsPipelineHandle pipeline) {
#ifndef NDEBUG
	assert(impl->inFrame);
	assert(pipeline);
	assert(impl->inRenderPass);
	assert(impl->pipelineUsed);
	impl->pipelineUsed  = false;
	impl->scissorSet    = false;
#endif  // NDEBUG

	impl->descriptorSetsDirty = true;

	const auto &p = impl->graphicsPipelines.get(pipeline);

	LOG_TODO("shadow state, set only necessary")
	glUseProgram(p.shader);
	if (p.desc.depthWrite_) {
		glDepthMask(GL_TRUE);
	} else {
		glDepthMask(GL_FALSE);
	}

	if (p.desc.depthTest_) {
		glEnable(GL_DEPTH_TEST);
	} else {
		glDisable(GL_DEPTH_TEST);
	}

	if (p.desc.cullFaces_) {
		glEnable(GL_CULL_FACE);
	} else {
		glDisable(GL_CULL_FACE);
	}

	if (p.desc.scissorTest_) {
		glEnable(GL_SCISSOR_TEST);
	} else {
		glDisable(GL_SCISSOR_TEST);
	}

	if (p.desc.blending_) {
		glEnable(GL_BLEND);
		LOG_TODO("get from GraphicsPipeline")
		glBlendEquation(GL_FUNC_ADD);
		glBlendFunc(p.srcBlend, p.destBlend);
		if (p.srcBlend == GL_CONSTANT_ALPHA || p.destBlend == GL_CONSTANT_ALPHA) {
			LOG_TODO("get from GraphicsPipeline")
			glBlendColor(0.5f, 0.5f, 0.5f, 0.5f);
		}
	} else {
		glDisable(GL_BLEND);
	}

	uint32_t oldMask = 0u;
	if (std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline)) {
		oldMask = impl->graphicsPipelines.get(std::get<GraphicsPipelineHandle>(impl->currentPipeline)).desc.vertexAttribMask;
	}
	uint32_t newMask = p.desc.vertexAttribMask;

	// enable/disable changed attributes
	uint32_t vattrChanged = oldMask ^ newMask;
	forEachSetBit(vattrChanged, [newMask] (uint32_t bit, uint32_t mask) {
		if (newMask & mask) {
			glEnableVertexAttribArray(bit);
		} else {
			glDisableVertexAttribArray(bit);
		}
	});

	impl->currentPipeline = pipeline;
}


void Renderer::bindIndexBuffer(BufferHandle handle, IndexFormat indexFormat) {
	assert(impl->inFrame);
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));

	const Buffer &buffer = impl->buffers.get(handle);
	assert(buffer.size > 0);
	assert(buffer.usage.test(BufferUsage::Index));
	if (buffer.ringBufferAlloc) {
		assert(buffer.buffer == impl->ringBuffer);
		assert(buffer.offset + buffer.size < impl->ringBufSize);
	} else {
		assert(buffer.buffer != 0);
		assert(buffer.offset == 0);
	}
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer.buffer);
	impl->indexBufByteOffset = buffer.offset;
	impl->indexFormat        = indexFormat;
}


void Renderer::bindVertexBuffer(unsigned int binding, BufferHandle handle) {
	assert(impl->inFrame);
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));

	const Buffer &buffer = impl->buffers.get(handle);
	assert(buffer.size >  0);
	assert(buffer.usage.test(BufferUsage::Vertex));
	if (buffer.ringBufferAlloc) {
		// this is not strictly correct since we might have reallocated the ringbuf bigger
		// but it should never fail, at worst it will not spot some errors immediately after realloc
		// which are rare events anyway
		assert(buffer.offset + buffer.size < impl->ringBufSize);
	} else {
		assert(buffer.buffer != 0);
		assert(buffer.offset == 0);
	}
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));
	const auto &p = impl->graphicsPipelines.get(std::get<GraphicsPipelineHandle>(impl->currentPipeline));

	glBindBuffer(GL_ARRAY_BUFFER, buffer.buffer);
	size_t stride = p.desc.vertexBuffers[binding].stride;
	size_t offset = buffer.offset;

	// set format on attributes
	const auto &attribs = p.desc.vertexAttribs;
	forEachSetBit(p.desc.vertexAttribMask, [&] (uint32_t bit, uint32_t /* mask */ ) {
		const auto &attr = attribs[bit];
		if (attr.bufBinding != binding) {
			return;
		}
		bool normalized = false;
		GLenum format = GL_NONE;
		switch (attr.format) {
		case VtxFormat::Float:
			format = GL_FLOAT;
			break;

		case VtxFormat::UNorm8:
			format = GL_UNSIGNED_BYTE;
			normalized = true;
			break;
		}

		glVertexAttribPointer(bit, attr.count, format, normalized ? GL_TRUE : GL_FALSE, stride, reinterpret_cast<const void *>(offset + attr.offset));
	});
}


void Renderer::bindDescriptorSet(PipelineType /* bindPoint */, unsigned int index, DSLayoutHandle layoutHandle, const void *data_, LayoutUsage /* rtLayoutUsage */) {
	assert(layoutHandle);
	assert(impl->inFrame);

	impl->descriptorSetsDirty = true;

	LOG_TODO("get shader bindings from current pipeline, use index")
	const DescriptorSetLayout &layout = impl->dsLayouts.get(layoutHandle);

	const char *data = reinterpret_cast<const char *>(data_);
	unsigned int descIndex = 0;
	for (const auto &l : layout.descriptors) {
		DSIndex idx;
		idx.set     = index;
		idx.binding = descIndex;

		switch (l.type) {
		case DescriptorType::End:
			// can't happen because createDesciptorSetLayout doesn't let it
			HEDLEY_UNREACHABLE();

		case DescriptorType::UniformBuffer: {
			// this is part of the struct, we know it's correctly aligned and right type
			BufferHandle handle = *reinterpret_cast<const BufferHandle *>(data + l.offset);
			const Buffer &buffer = impl->buffers.get(handle);
			assert(buffer.size > 0);
			assert(buffer.usage.test(BufferUsage::Uniform));
			if (buffer.ringBufferAlloc) {
				assert(buffer.buffer == impl->ringBuffer);
				assert(buffer.offset + buffer.size < impl->ringBufSize);
			} else {
				assert(buffer.buffer != 0);
				assert(buffer.offset == 0);
			}
			impl->descriptors[idx] = handle;
		} break;

		case DescriptorType::StorageBuffer: {
			BufferHandle handle = *reinterpret_cast<const BufferHandle *>(data + l.offset);
			const Buffer &buffer = impl->buffers.get(handle);
			assert(buffer.size  > 0);
			assert(buffer.usage.test(BufferUsage::Storage));
			if (buffer.ringBufferAlloc) {
				assert(buffer.buffer == impl->ringBuffer);
				assert(buffer.offset + buffer.size < impl->ringBufSize);
			} else {
				assert(buffer.buffer != 0);
				assert(buffer.offset == 0);
			}
			impl->descriptors[idx] = handle;
		} break;

		case DescriptorType::Sampler: {
			SamplerHandle handle = *reinterpret_cast<const SamplerHandle *>(data + l.offset);

#ifndef NDEBUG
			const auto &sampler = impl->samplers.get(handle);
			assert(sampler.sampler);
#endif  // NDEBUG

			impl->descriptors[idx] = handle;
		} break;

		case DescriptorType::Texture: {
			TextureHandle texHandle = *reinterpret_cast<const TextureHandle *>(data + l.offset);

#ifndef NDEBUG
			const Texture &tex = impl->textures.get(texHandle);
			assert(tex.tex);
			assert(tex.usage.test(TextureUsage::Sampling));
#endif  // NDEBUG

			impl->descriptors[idx] = texHandle;
		} break;

		case DescriptorType::CombinedSampler: {
			const CSampler &combined = *reinterpret_cast<const CSampler *>(data + l.offset);

#ifndef NDEBUG
			const Texture &tex = impl->textures.get(combined.tex);
			assert(tex.tex);
			assert(tex.usage.test(TextureUsage::Sampling));

			const auto &sampler = impl->samplers.get(combined.sampler);
			assert(sampler.sampler);
#endif  // NDEBUG

			impl->descriptors[idx] = combined;
		} break;

		case DescriptorType::StorageImageWrite: {
			TextureHandle texHandle = *reinterpret_cast<const TextureHandle *>(data + l.offset);

#ifndef NDEBUG
			const Texture &tex = impl->textures.get(texHandle);
			assert(tex.tex);
			assert(tex.usage.test(TextureUsage::StorageWrite));
#endif  // NDEBUG

			impl->descriptors[idx] = texHandle;
		} break;

		}

		descIndex++;
	}
}


HEDLEY_PURE bool RendererImpl::isRenderPassCompatible(const RenderPass &pass, const Framebuffer &fb) {
	if (pass.desc.numSamples_ != fb.numSamples) {
		return false;
	}

	if (fb.desc.depthStencil_) {
		const auto &depthRT DEBUG_ASSERTED = renderTargets.get(fb.desc.depthStencil_);
		assert(depthRT.format == fb.depthStencilFormat);

		if (pass.desc.depthStencil_.format != fb.depthStencilFormat) {
			return false;
		}
	} else {
		assert(fb.depthStencilFormat == Format::Invalid);
		if (pass.desc.depthStencil_.format != Format::Invalid) {
			return false;
		}
	}

	for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
		if (fb.desc.colors_[i]) {
			const auto &colorRT DEBUG_ASSERTED = renderTargets.get(fb.desc.colors_[i]);
			assert(colorRT.format == fb.colorFormats[i]);

			if (pass.desc.colorRTs_[i].format != fb.colorFormats[i]) {
				return false;
			}
		} else {
			assert(fb.colorFormats[i] == Format::Invalid);
			if (pass.desc.colorRTs_[i].format != Format::Invalid) {
				return false;
			}
		}
	}

	return true;
}


void RendererImpl::rebindDescriptorSets() {
	assert(descriptorSetsDirty);
	assert(!std::holds_alternative<std::nullopt_t>(currentPipeline));

	// abusing a lambda because can't default-initialize a reference
	const ShaderResources &resources = [&] () {
		if (std::holds_alternative<GraphicsPipelineHandle>(currentPipeline)) {
            return graphicsPipelines.get(std::get<GraphicsPipelineHandle>(currentPipeline)).resources;
		} else if (std::holds_alternative<ComputePipelineHandle>(currentPipeline)) {
            return computePipelines.get(std::get<ComputePipelineHandle>(currentPipeline)).resources;
		}

		HEDLEY_UNREACHABLE();
	} ();

	LOG_TODO("only change what is necessary")
	for (unsigned int i = 0; i < resources.ubos.size(); i++) {
		const auto &r = resources.ubos.at(i);
		const auto &d = descriptors.at(r);
		const Buffer &buffer = buffers.get(std::get<BufferHandle>(d));
		assert(resources.uboSizes[i] <= buffer.size);
		glBindBufferRange(GL_UNIFORM_BUFFER, i, buffer.buffer, buffer.offset, buffer.size);
	}

	for (unsigned int i = 0; i < resources.ssbos.size(); i++) {
		const auto &r = resources.ssbos.at(i);
		const auto &d = descriptors.at(r);
		const Buffer &buffer = buffers.get(std::get<BufferHandle>(d));
		glBindBufferRange(GL_SHADER_STORAGE_BUFFER, i, buffer.buffer, buffer.offset, buffer.size);
	}

	for (unsigned int i = 0; i < resources.textures.size(); i++) {
		const auto &r = resources.textures.at(i);
		const auto &d = descriptors.at(r);

		if (std::holds_alternative<CSampler>(d)) {
			const CSampler &combined = std::get<CSampler>(d);
			const Texture &tex  = textures.get(combined.tex);
			glActiveTexture(GL_TEXTURE0 + i);
			glBindTexture(tex.target, tex.tex);
		} else if (std::holds_alternative<TextureHandle>(d)) {
			const TextureHandle &handle = std::get<TextureHandle>(d);
			const Texture &tex  = textures.get(handle);
			glActiveTexture(GL_TEXTURE0 + i);
			glBindTexture(tex.target, tex.tex);
		} else {
			HEDLEY_UNREACHABLE();
		}
	}

	for (unsigned int i = 0; i < resources.samplers.size(); i++) {
		const auto &r = resources.samplers.at(i);
		const auto &d = descriptors.at(r);
		if (std::holds_alternative<CSampler>(d)) {
			const CSampler &combined = std::get<CSampler>(d);
			const auto &sampler = samplers.get(combined.sampler);
			glBindSampler(i, sampler.sampler);
		} else if (std::holds_alternative<SamplerHandle>(d)) {
			const SamplerHandle &handle = std::get<SamplerHandle>(d);
			const auto &sampler = samplers.get(handle);
			glBindSampler(i, sampler.sampler);
		} else {
			HEDLEY_UNREACHABLE();
		}
	}

	for (unsigned int i = 0; i < resources.storageImages.size(); i++) {
		const auto &r = resources.storageImages.at(i);
		const auto &d = descriptors.at(r);
		assert(std::holds_alternative<TextureHandle>(d));
		const TextureHandle &handle = std::get<TextureHandle>(d);
		const Texture &tex = textures.get(handle);
		LOG_TODO("implement read and read/write storage images")
		glBindImageTexture(i, tex.tex, 0, GL_FALSE, 0, GL_WRITE_ONLY, glTexFormat(tex.format));
	}

	descriptorSetsDirty = false;
}


void Renderer::clearTexture(TextureHandle target) {
	assert(target);

	// only for clearing compute storage images outside of a renderpass
	assert(!impl->inRenderPass);

	const auto &tex = impl->textures.get(target);
	assert(tex.renderTarget);
	assert(tex.usage.test(TextureUsage::BlitDestination));
	assert(tex.usage.test(TextureUsage::RenderTarget));
	assert(tex.usage.test(TextureUsage::StorageWrite));

	uint32_t zero = 0;
	glClearTexImage(tex.tex, 0, GL_RGBA, GL_UNSIGNED_BYTE, &zero);
}


void Renderer::blit(RenderTargetHandle source, RenderTargetHandle target) {
	assert(source);
	assert(target);

	assert(!impl->inRenderPass);

	LOG_TODO("check they're both color targets")
	// or implement depth blit

	auto &srcRT = impl->renderTargets.get(source);
	assert(srcRT.numSamples  == 1);
	assert(srcRT.width       >  0);
	assert(srcRT.height      >  0);
	assert(srcRT.currentLayout == Layout::TransferSrc);
	assert(srcRT.texture);
	assert(srcRT.usage.test(TextureUsage::BlitSource));
	if (srcRT.helperFBO == 0) {
		impl->createRTHelperFBO(srcRT);
	}
	assert(srcRT.helperFBO != 0);

	auto &destRT = impl->renderTargets.get(target);
	assert(destRT.numSamples == 1);
	assert(destRT.width      >  0);
	assert(destRT.height     >  0);
	assert(destRT.currentLayout == Layout::TransferDst);
	assert(destRT.texture);
	assert(destRT.usage.test(TextureUsage::BlitDestination));
	if (destRT.helperFBO == 0) {
		impl->createRTHelperFBO(destRT);
	}
	assert(destRT.helperFBO != 0);

	assert(srcRT.helperFBO   != destRT.helperFBO);
	assert(srcRT.width       == destRT.width);
	assert(srcRT.height      == destRT.height);

	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, destRT.helperFBO);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, srcRT.helperFBO);
	glBlitFramebuffer(0, 0, srcRT.width, srcRT.height
	                , 0, 0, destRT.width, destRT.height
	                , GL_COLOR_BUFFER_BIT, GL_NEAREST);
}


void Renderer::resolveMSAA(RenderTargetHandle source, RenderTargetHandle target, LayoutUsage layoutUsage) {
	assert(source);
	assert(target);

	assert(!impl->inRenderPass);

	LOG_TODO("check they're both color targets")

	auto &srcRT = impl->renderTargets.get(source);
	assert(isColorFormat(srcRT.format));
	assert(srcRT.numSamples  >  1);
	assert(srcRT.width       >  0);
	assert(srcRT.height      >  0);
	switch (layoutUsage) {
	case LayoutUsage::Specific:
		assert(srcRT.currentLayout == Layout::TransferSrc);
		break;

	case LayoutUsage::General:
		assert(srcRT.currentLayout == Layout::General);
		break;
	}
	assert(srcRT.texture);
	assert(srcRT.usage.test(TextureUsage::ResolveSource));
	if (srcRT.helperFBO == 0) {
		impl->createRTHelperFBO(srcRT);
	}
	assert(srcRT.helperFBO != 0);

	auto &destRT = impl->renderTargets.get(target);
	assert(isColorFormat(destRT.format));
	assert(destRT.numSamples == 1);
	assert(destRT.width      >  0);
	assert(destRT.height     >  0);
	switch (layoutUsage) {
	case LayoutUsage::Specific:
	assert(destRT.currentLayout == Layout::TransferDst);
		break;

	case LayoutUsage::General:
		assert(destRT.currentLayout == Layout::General);
		break;
	}
	assert(destRT.texture);
	assert(destRT.usage.test(TextureUsage::ResolveDestination));
	if (destRT.helperFBO == 0) {
		impl->createRTHelperFBO(destRT);
	}
	assert(destRT.helperFBO != 0);

	assert(srcRT.helperFBO   != destRT.helperFBO);
	assert(srcRT.format      == destRT.format);
	assert(srcRT.width       == destRT.width);
	assert(srcRT.height      == destRT.height);

	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, destRT.helperFBO);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, srcRT.helperFBO);
	glBlitFramebuffer(0, 0, srcRT.width, srcRT.height
	                , 0, 0, destRT.width, destRT.height
	                , GL_COLOR_BUFFER_BIT, GL_LINEAR);
}


void Renderer::draw(unsigned int firstVertex, unsigned int vertexCount) {
#ifndef NDEBUG
	assert(impl->inRenderPass);
	assert(vertexCount > 0);
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));
	const auto &p = impl->graphicsPipelines.get(std::get<GraphicsPipelineHandle>(impl->currentPipeline));
	assert(!p.desc.scissorTest_ || impl->scissorSet);
	impl->pipelineUsed = true;
#endif //  NDEBUG

	if (impl->descriptorSetsDirty) {
		impl->rebindDescriptorSets();
	}
	assert(!impl->descriptorSetsDirty);

	LOG_TODO("get primitive from current pipeline")
	glDrawArrays(GL_TRIANGLES, firstVertex, vertexCount);
}


void Renderer::drawIndexedInstanced(unsigned int vertexCount, unsigned int instanceCount) {
#ifndef NDEBUG
	assert(impl->inRenderPass);
	assert(instanceCount > 0);
	assert(vertexCount > 0);
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));
	const auto &p = impl->graphicsPipelines.get(std::get<GraphicsPipelineHandle>(impl->currentPipeline));
	assert(!p.desc.scissorTest_ || impl->scissorSet);
	impl->pipelineUsed = true;
#endif //  NDEBUG

	if (impl->descriptorSetsDirty) {
		impl->rebindDescriptorSets();
	}
	assert(!impl->descriptorSetsDirty);

	LOG_TODO("get primitive from current pipeline")
	GLenum format = glIndexFormat(impl->indexFormat);
	auto ptr = reinterpret_cast<const void *>(impl->indexBufByteOffset);
	if (instanceCount == 1) {
		glDrawElements(GL_TRIANGLES, vertexCount, format, ptr);
	} else {
		glDrawElementsInstanced(GL_TRIANGLES, vertexCount, format, ptr, instanceCount);
	}
}


void Renderer::drawIndexed(unsigned int vertexCount, unsigned int firstIndex) {
#ifndef NDEBUG
	assert(impl->inRenderPass);
	assert(vertexCount > 0);
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));
	const auto &p = impl->graphicsPipelines.get(std::get<GraphicsPipelineHandle>(impl->currentPipeline));
	assert(!p.desc.scissorTest_ || impl->scissorSet);
	impl->pipelineUsed = true;
#endif //  NDEBUG

	if (impl->descriptorSetsDirty) {
		impl->rebindDescriptorSets();
	}
	assert(!impl->descriptorSetsDirty);

	GLenum format        = glIndexFormat(impl->indexFormat);
	unsigned int idxSize = glIndexSize(impl->indexFormat);
	auto ptr = reinterpret_cast<const char *>(firstIndex * idxSize + impl->indexBufByteOffset);
	LOG_TODO("get primitive from current pipeline")
	glDrawElements(GL_TRIANGLES, vertexCount, format, ptr);
}


void Renderer::drawIndexedVertexOffset(unsigned int vertexCount, unsigned int firstIndex, unsigned int vertexOffset) {
#ifndef NDEBUG
	assert(impl->inRenderPass);
	assert(vertexCount > 0);
	assert(std::holds_alternative<GraphicsPipelineHandle>(impl->currentPipeline));
	const auto &p = impl->graphicsPipelines.get(std::get<GraphicsPipelineHandle>(impl->currentPipeline));
	assert(!p.desc.scissorTest_ || impl->scissorSet);
	impl->pipelineUsed = true;
#endif //  NDEBUG

	if (impl->descriptorSetsDirty) {
		impl->rebindDescriptorSets();
	}
	assert(!impl->descriptorSetsDirty);

	GLenum format        = glIndexFormat(impl->indexFormat);
	unsigned int idxSize = glIndexSize(impl->indexFormat);
	auto ptr = reinterpret_cast<const char *>(firstIndex * idxSize + impl->indexBufByteOffset);
	LOG_TODO("get primitive from current pipeline")
	glDrawElementsBaseVertex(GL_TRIANGLES, vertexCount, format, ptr, vertexOffset);
}


void Renderer::dispatchCompute2D(unsigned int xGroups, unsigned int yGroups) {
#ifndef NDEBUG
	assert(impl->features.computeShader);
	assert(!impl->inRenderPass);
	assert(std::holds_alternative<ComputePipelineHandle>(impl->currentPipeline));
	assert(xGroups > 0);
	assert(yGroups > 0);
	impl->pipelineUsed = true;
	LOG_TODO("check compute pipeline was created with proper dimensionality")
#endif //  NDEBUG

	if (impl->descriptorSetsDirty) {
		impl->rebindDescriptorSets();
	}
	assert(!impl->descriptorSetsDirty);

	glDispatchCompute(xGroups, yGroups, 1);
}


DebugGroupHandle Renderer::beginDebugGroup(const std::string &name) {
	assert(impl->inFrame);
	assert(!name.empty());

	if (impl->tracing) {
		glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, name.c_str());
	}

	impl->activeDebugGroups++;
	return DebugGroupHandle(impl->activeDebugGroups);
}


void Renderer::endDebugGroup(DebugGroupHandle &&g) {
	assert(impl->inFrame);
	assert(g.count != 0);
	assert(g.count == impl->activeDebugGroups);
	assert(impl->activeDebugGroups > 0);
	impl->activeDebugGroups--;
	g.count = 0;

#ifdef HANDLE_OWNERSHIP_DEBUG
	assert(g.owned);
	g.owned = false;
#endif  // HANDLE_OWNERSHIP_DEBUG

	if (impl->tracing) {
		glPopDebugGroup();
	}
}


} // namespace renderer


#endif //  RENDERER_OPENGL
