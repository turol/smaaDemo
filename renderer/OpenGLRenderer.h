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


#ifndef OPENGLRENDERER_H
#define OPENGLRENDERER_H


#ifdef USE_GLEW

#include <GL/glew.h>

#define GL_SUPPORTED_VERSION(major, minor)  GLEW_VERSION_ ## major ## _ ## minor
#define GL_SUPPORTED_EXT(name)              GLEW_ ## name

#elif defined(USE_EPOXY)

#include <epoxy/gl.h>

#define GL_SUPPORTED_VERSION(major, minor)  (epoxy_gl_version() > (major * 10 + minor))
#define GL_SUPPORTED_EXT(name)              epoxy_has_gl_extension("GL_" HEDLEY_STRINGIFY(name))

#else  // GL header

#define GL_GLEXT_PROTOTYPES 1

#include <GL/gl.h>

#define GL_SUPPORTED_VERSION(major, minor)  (20 > (major * 10 + minor))
#define GL_SUPPORTED_EXT(name)              false

#endif  // GL header


#include <variant>


namespace spirv_cross {


class CompilerGLSL;


}  // namespace spirv_cross


namespace renderer {


struct ShaderResources {
	std::vector<DSIndex>        ubos;
	std::vector<DSIndex>        ssbos;
	std::vector<DSIndex>        textures;
	std::vector<DSIndex>        samplers;
	std::vector<DSIndex>        storageImages;

	// TODO: debug only, hide when NDEBUG
	std::vector<uint32_t>       uboSizes;


	ShaderResources() {}
	~ShaderResources() {}

	ShaderResources(const ShaderResources &)                = default;
	ShaderResources(ShaderResources &&) noexcept            = default;

	ShaderResources &operator=(const ShaderResources &)     = default;
	ShaderResources &operator=(ShaderResources &&) noexcept = default;

};


struct Buffer {
	bool           ringBufferAlloc  = false;
	uint32_t       size             = 0;
	uint32_t       offset           = 0;
	GLuint         buffer           = 0;
	BufferUsageSet usage;


	Buffer() {}

	Buffer(const Buffer &)            = delete;
	Buffer &operator=(const Buffer &) = delete;

	Buffer(Buffer &&other) noexcept
	: ringBufferAlloc(other.ringBufferAlloc)
	, size(other.size)
	, offset(other.offset)
	, buffer(other.buffer)
	, usage(other.usage)
	{
		other.ringBufferAlloc = false;
		other.size            = 0;
		other.offset          = 0;
		other.buffer          = 0;
		other.usage.reset();
	}

	Buffer &operator=(Buffer &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		assert(!buffer);

		ringBufferAlloc       = other.ringBufferAlloc;
		size                  = other.size;
		offset                = other.offset;
		buffer                = other.buffer;
		usage                 = other.usage;

		other.ringBufferAlloc = false;
		other.size            = 0;
		other.offset          = 0;
		other.buffer          = 0;
		other.usage.reset();

		return *this;
	}

	~Buffer() {
		assert(!ringBufferAlloc);
		assert(size   == 0);
		assert(offset == 0);
		assert(!buffer);
		assert(!usage.any());
	}
};


struct DescriptorSetLayout {
	std::vector<DescriptorLayout>  descriptors;


	DescriptorSetLayout() {}

	DescriptorSetLayout(const DescriptorSetLayout &)            = delete;
	DescriptorSetLayout &operator=(const DescriptorSetLayout &) = delete;

	DescriptorSetLayout(DescriptorSetLayout &&other) noexcept
	: descriptors(std::move(other.descriptors))
	{
		assert(other.descriptors.empty());
	}

	DescriptorSetLayout &operator=(DescriptorSetLayout &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		descriptors  = std::move(other.descriptors);
		assert(other.descriptors.empty());

		return *this;
	}

	~DescriptorSetLayout() {
	}
};


struct FragmentShader {
	std::string            name;
	std::vector<uint32_t>  spirv;
	ShaderMacros           macros;


	FragmentShader()
	{
	}

	FragmentShader(const FragmentShader &)            = delete;
	FragmentShader &operator=(const FragmentShader &) = delete;

	FragmentShader(FragmentShader &&other) noexcept
	: name(std::move(other.name))
	, spirv(std::move(other.spirv))
	, macros(std::move(other.macros))
	{
		assert(other.name.empty());
		assert(other.spirv.empty());
	}

	FragmentShader &operator=(FragmentShader &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		name            = std::move(other.name);
		spirv           = std::move(other.spirv);
		macros          = std::move(other.macros);

		assert(other.name.empty());
		assert(other.spirv.empty());

		return *this;
	}

	~FragmentShader() {
	}
};


struct Framebuffer {
	GLuint                                       fbo                 = 0;
	unsigned int                                 width               = 0;
	unsigned int                                 height              = 0;
	unsigned int                                 numSamples          = 0;
	bool                                         sRGB                = false;
	RenderPassHandle                             renderPass;
	FramebufferDesc                              desc;
	std::array<Format, MAX_COLOR_RENDERTARGETS>  colorFormats;
	Format                                       depthStencilFormat  = Format::Invalid;


	Framebuffer(const Framebuffer &)            = delete;
	Framebuffer &operator=(const Framebuffer &) = delete;

	Framebuffer(Framebuffer &&other) noexcept
	: fbo(other.fbo)
	, width(other.width)
	, height(other.height)
	, numSamples(other.numSamples)
	, sRGB(other.sRGB)
	, renderPass(std::move(other.renderPass))
	, desc(other.desc)
	, depthStencilFormat(other.depthStencilFormat)
	{
		other.fbo          = 0;
		other.width        = 0;
		other.height       = 0;
		other.numSamples   = 0;
		other.sRGB         = false;
		other.desc         = FramebufferDesc();
		for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
			colorFormats[i]       = other.colorFormats[i];
			other.colorFormats[i] = Format::Invalid;
		}
		other.depthStencilFormat = Format::Invalid;
	}

	Framebuffer &operator=(Framebuffer &&other) noexcept = delete;

	Framebuffer() {
		for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
			colorFormats[i] = Format::Invalid;
		}
	}

	~Framebuffer() {
		assert(fbo == 0);
		assert(numSamples == 0);
		assert(depthStencilFormat == Format::Invalid);
	}
};


struct PipelineBase {
	GLuint                shader     = 0;
	ShaderResources       resources;

	PipelineBase()
	: shader(0)
	{
	}

	PipelineBase(const PipelineBase &)            = delete;
	PipelineBase &operator=(const PipelineBase &) = delete;

	PipelineBase(PipelineBase &&other)
	: shader(other.shader)
	, resources(std::move(other.resources))
	{
		other.shader  = 0;
	}

	PipelineBase &operator=(PipelineBase &&other) {
		if (this == &other) {
			return *this;
		}

		assert(this->shader == 0);

		this->shader    = other.shader;
		this->resources = std::move(other.resources);

		other.shader    = 0;

		return *this;
	}

	~PipelineBase() {
		assert(shader == 0);
	}
};


struct ComputePipeline : public PipelineBase {

	ComputePipeline(const ComputePipeline &)            = delete;
	ComputePipeline &operator=(const ComputePipeline &) = delete;

	ComputePipeline(ComputePipeline &&other) noexcept
	: PipelineBase(std::move(other))
	{
	}

	ComputePipeline &operator=(ComputePipeline &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		PipelineBase::operator=(std::move(other));

		return *this;
	}

	ComputePipeline()
	{
	}


	~ComputePipeline() {
	}
};


struct GraphicsPipeline : public PipelineBase {
	GLenum                srcBlend   = GL_ONE;
	GLenum                destBlend  = GL_ZERO;
	GraphicsPipelineDesc  desc;


	GraphicsPipeline(const GraphicsPipeline &)            = delete;
	GraphicsPipeline &operator=(const GraphicsPipeline &) = delete;

	GraphicsPipeline(GraphicsPipeline &&other) noexcept
	: PipelineBase(std::move(other))
	, srcBlend(other.srcBlend)
	, destBlend(other.destBlend)
	, desc(other.desc)
	{
		other.srcBlend  = GL_NONE;
		other.destBlend = GL_NONE;
		other.desc      = GraphicsPipelineDesc();
	}

	GraphicsPipeline &operator=(GraphicsPipeline &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		PipelineBase::operator=(std::move(other));

		srcBlend        = other.srcBlend;
		destBlend       = other.destBlend;
		desc            = other.desc;

		other.srcBlend  = GL_NONE;
		other.destBlend = GL_NONE;
		other.desc      = GraphicsPipelineDesc();

		return *this;
	}

	GraphicsPipeline()
	{
	}


	~GraphicsPipeline() {
	}
};


struct RenderPass {
	RenderPassDesc                                  desc;
	std::array<glm::vec4, MAX_COLOR_RENDERTARGETS>  colorClearValues;
	float                                           depthClearValue  = 1.0f;
	GLbitfield                                      clearMask        = 0;


	RenderPass() {}

	RenderPass(const RenderPass &) = delete;
	RenderPass &operator=(const RenderPass &) = delete;

	RenderPass(RenderPass &&other) noexcept
	: desc(other.desc)
	, depthClearValue(other.depthClearValue)
	, clearMask(other.clearMask)
	{
		for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
			colorClearValues[i] = other.colorClearValues[i];
		}
	}

	RenderPass &operator=(RenderPass &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		desc            = other.desc;
		for (unsigned int i = 0; i < MAX_COLOR_RENDERTARGETS; i++) {
			colorClearValues[i] = other.colorClearValues[i];
		}
		depthClearValue = other.depthClearValue;
		clearMask       = other.clearMask;

		return *this;
	}

	~RenderPass() {
	}
};


struct RenderTarget {
	unsigned int     width           = 0;
	unsigned int     height          = 0;
	unsigned int     numSamples      = 0;
	Layout           currentLayout   = Layout::Undefined;
	TextureHandle    texture;
	TextureHandle    additionalView;
	GLuint           helperFBO       = 0;
	Format           format          = Format::Invalid;
	TextureUsageSet  usage;


	RenderTarget()
	{
	}

	RenderTarget(const RenderTarget &)            = delete;
	RenderTarget &operator=(const RenderTarget &) = delete;

	RenderTarget(RenderTarget &&other) noexcept
	: width(other.width)
	, height(other.height)
	, numSamples(other.numSamples)
	, currentLayout(other.currentLayout)
	, texture(std::move(other.texture))
	, additionalView(std::move(other.additionalView))
	, helperFBO(other.helperFBO)
	, format(other.format)
	, usage(other.usage)
	{
		other.width           = 0;
		other.height          = 0;
		other.numSamples      = 0;
		other.currentLayout   = Layout::Undefined;
		other.texture.reset();
		other.additionalView.reset();
		other.helperFBO       = 0;
		other.format          = Format::Invalid;
		other.usage.reset();
	}

	RenderTarget &operator=(RenderTarget &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		assert(!helperFBO);
		assert(!texture);

		width                 = other.width;
		height                = other.height;
		numSamples            = other.numSamples;
		currentLayout         = other.currentLayout;
		texture               = other.texture;
		additionalView        = other.additionalView;
		helperFBO             = other.helperFBO;
		format                = other.format;
		usage                 = other.usage;

		other.width           = 0;
		other.height          = 0;
		other.numSamples      = 0;
		other.currentLayout   = Layout::Undefined;
		other.helperFBO       = 0;
		other.format          = Format::Invalid;
		other.usage.reset();

		return *this;
	}

	~RenderTarget() {
		assert(numSamples == 0);
		assert(helperFBO  == 0);
		assert(!texture);
		assert(usage.none());
	}

};


struct Sampler {
	GLuint sampler  = 0;


	Sampler()
	{
	}

	Sampler(const Sampler &)            = delete;
	Sampler &operator=(const Sampler &) = delete;

	Sampler(Sampler &&other) noexcept
	: sampler(other.sampler)
	{
		other.sampler = 0;
	}

	Sampler &operator=(Sampler &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		sampler       = other.sampler;

		other.sampler = 0;

		return *this;
	}

	~Sampler()
	{
		assert(!sampler);
	}
};


struct Texture {
	unsigned int     width         = 0;
	unsigned int     height        = 0;
	bool             renderTarget  = false;
	GLuint           tex           = 0;
	GLenum           target        = GL_NONE;
	Format           format        = Format::Invalid;
	TextureUsageSet  usage;


	Texture()
	{
	}


	Texture(const Texture &)            = delete;
	Texture &operator=(const Texture &) = delete;

	Texture(Texture &&other) noexcept
	: width(other.width)
	, height(other.height)
	, renderTarget(other.renderTarget)
	, tex(other.tex)
	, target(other.target)
	, format(other.format)
	, usage(other.usage)
	{
		other.tex          = 0;
		other.width        = 0;
		other.height       = 0;
		other.renderTarget = false;
		other.target       = GL_NONE;
		other.format       = Format::Invalid;
		other.usage.reset();
	}

	Texture &operator=(Texture &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		width              = other.width;
		height             = other.height;
		renderTarget       = other.renderTarget;
		tex                = other.tex;
		target             = other.target;
		format             = other.format;
		usage              = other.usage;

		other.width        = 0;
		other.height       = 0;
		other.renderTarget = false;
		other.tex          = 0;
		other.target       = GL_NONE;
		other.format       = Format::Invalid;
		other.usage.reset();

		return *this;
	}

	~Texture() {
		// it should have been deleted by Renderer before destroying this
		assert(tex == 0);
		assert(!renderTarget);
		assert(target == GL_NONE);
		assert(format == Format::Invalid);
		assert(usage.none());
	}
};


struct VertexShader {
	std::string            name;
	std::vector<uint32_t>  spirv;
	ShaderMacros           macros;


	VertexShader()
	{
	}


	VertexShader(const VertexShader &)            = delete;
	VertexShader &operator=(const VertexShader &) = delete;

	VertexShader(VertexShader &&other) noexcept
	: name(std::move(other.name))
	, spirv(std::move(other.spirv))
	, macros(other.macros)
	{
		assert(other.name.empty());
		assert(other.spirv.empty());
	}

	VertexShader &operator=(VertexShader &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		spirv           = std::move(other.spirv);
		name            = std::move(other.name);
		macros          = std::move(other.macros);

		assert(other.spirv.empty());
		assert(other.name.empty());

		return *this;
	}

	~VertexShader() {
	}
};


using Descriptor = std::variant<BufferHandle, CSampler, SamplerHandle, TextureHandle>;


struct Frame : public FrameBase {
	bool                      outstanding       = false;
	unsigned int              usedRingBufPtr    = 0;
	std::vector<BufferHandle> ephemeralBuffers;
	GLsync                    fence             = nullptr;


	Frame() {}

	~Frame() {
		assert(!outstanding);
		assert(!fence);
		assert(ephemeralBuffers.empty());
	}

	Frame(const Frame &)            = delete;
	Frame &operator=(const Frame &) = delete;

	Frame(Frame &&other) noexcept
	: FrameBase(std::move(other))
	, outstanding(other.outstanding)
	, usedRingBufPtr(other.usedRingBufPtr)
	, ephemeralBuffers(std::move(other.ephemeralBuffers))
	, fence(other.fence)
	{
		other.outstanding     = false;
		other.fence           = nullptr;
		other.usedRingBufPtr  = 0;
		assert(other.ephemeralBuffers.empty());
	}

	Frame &operator=(Frame &&other) noexcept {
		if (this == &other) {
			return *this;
		}

		FrameBase::operator=(std::move(other));

		assert(!outstanding);
		outstanding            = other.outstanding;
		other.outstanding      = false;

		lastFrameNum           = other.lastFrameNum;

		usedRingBufPtr         = other.usedRingBufPtr;
		other.usedRingBufPtr   = 0;

		assert(!fence);
		fence                  = other.fence;
		other.fence            = nullptr;

		assert(ephemeralBuffers.empty());
		ephemeralBuffers       = std::move(other.ephemeralBuffers);
		assert(other.ephemeralBuffers.empty());

		return *this;
	}
};


struct RendererImpl : public RendererBase {
	SDL_Window                                              *window             = nullptr;
	SDL_GLContext                                           context             = nullptr;
	bool                                                    gles                = false;
	unsigned int                                            glslVersion         = 330;

	HashMap<GLenum, int>                                    glValues;

	std::vector<Frame>                                      frames;

	ResourceContainer<Buffer>                               buffers;
	ResourceContainer<ComputePipeline>                      computePipelines;
	ResourceContainer<DescriptorSetLayout, uint32_t, true>  dsLayouts;
	ResourceContainer<FragmentShader, uint32_t, true>       fragmentShaders;
	ResourceContainer<Framebuffer>                          framebuffers;
	ResourceContainer<GraphicsPipeline>                     graphicsPipelines;
	ResourceContainer<RenderPass>                           renderPasses;
	ResourceContainer<RenderTarget>                         renderTargets;
	ResourceContainer<Sampler>                              samplers;
	ResourceContainer<Texture>                              textures;
	ResourceContainer<VertexShader, uint32_t, true>         vertexShaders;

	GLuint                                                  ringBuffer          = 0;
	char                                                    *persistentMapping  = nullptr;

	bool                                                    descriptorSetsDirty = true;
	HashMap<DSIndex, Descriptor>                            descriptors;

	GLuint                                                  vao                 = 0;
	IndexFormat                                             indexFormat         = IndexFormat::b32;
	unsigned int                                            indexBufByteOffset  = 0;


	bool isRenderPassCompatible(const RenderPass &pass, const Framebuffer &fb);

	void rebindDescriptorSets();

	void recreateSwapchain();
	void recreateRingBuffer(unsigned int newSize);
	unsigned int ringBufferAllocate(unsigned int size, unsigned int alignPower);

	void waitForFrame(unsigned int frameIdx);
	void deleteFrameInternal(Frame &f);

	void createRTHelperFBO(RenderTarget &rt);

	explicit RendererImpl(const RendererDesc &desc);

	~RendererImpl();

	std::vector<char> spirv2glsl(std::string_view name, const ShaderMacros &macros, spirv_cross::CompilerGLSL &glsl);

	GLuint createShader(GLenum type, const std::string &name, const ShaderMacros &macros, spirv_cross::CompilerGLSL &glsl);

	VertexShaderHandle   createVertexShader(const std::string &name, const std::string &entryPoint, const ShaderMacros &macros, ShaderLanguage shaderLanguage);
	FragmentShaderHandle createFragmentShader(const std::string &name, const std::string &entryPoint, const ShaderMacros &macros, ShaderLanguage shaderLanguage);

	void waitForDeviceIdle();
};


} // namespace renderer


#endif  // OPENGLRENDERER_H
