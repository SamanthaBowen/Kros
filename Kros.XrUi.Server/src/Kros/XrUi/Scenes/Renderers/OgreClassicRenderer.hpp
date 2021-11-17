#ifndef Kros_XrUi_Scenes_OgreClassicRenderer_hpp
#define Kros_XrUi_Scenes_OgreClassicRenderer_hpp

#include "Renderer.hpp"

namespace Kros::XrUi::Scenes
{
	class TriangleList;

	namespace detail
	{
		class OgreClassicTopologyImpl;
		class OgreClassicVertexBufferImpl;
		struct OgreClassicShaderImpl;
		struct OgreClassicGraphicsProgramImpl;
	}

	class OgreClassicRenderer :
		public Renderer
	{
		friend detail::OgreClassicGraphicsProgramImpl;

		public:
			OgreClassicRenderer();
			~OgreClassicRenderer();

			virtual ImageHandle MakeImage(Image image, size_t targetMipmapCount) override final;

			virtual DynamicImageHandle MakeDynamicImage
			(
				ImageFormat format,
				bool writeOnly, bool isAttachable
			) override final;

			virtual MeshHandle MakeMesh(Mesh mesh) override final;
			virtual RenderTargetHandle MakeRenderTarget(RenderTarget renderTarget) override final;
			virtual SamplerHandle MakeSampler() override final;
			virtual TopologyHandle MakeTopology(Topology topology) override final;
			virtual VertexBufferHandle MakeVertexBuffer(StructBuffer vertexBuffer) override final;
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;

			std::shared_ptr<detail::OgreClassicTopologyImpl> GetImpl(TopologyHandle handle);
			std::shared_ptr<detail::OgreClassicVertexBufferImpl> GetImpl(VertexBufferHandle handle);
			std::shared_ptr<detail::OgreClassicShaderImpl> GetImpl(ShaderHandle handle);
			std::shared_ptr<detail::OgreClassicGraphicsProgramImpl> GetImpl(GraphicsProgramHandle handle);

			virtual std::shared_ptr<ShaderImpl> MakeShaderImpl(GlslShader shader) override final;
			virtual std::shared_ptr<GraphicsProgramImpl> MakeGraphicsProgramImpl(GraphicsProgram graphicsProgram) override final;
	};
}

#endif
