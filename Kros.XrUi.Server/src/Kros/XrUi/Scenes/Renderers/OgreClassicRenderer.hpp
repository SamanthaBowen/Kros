#ifndef Kros_XrUi_Scenes_OgreClassicRenderer_hpp
#define Kros_XrUi_Scenes_OgreClassicRenderer_hpp

#include "Renderer.hpp"

namespace Kros::XrUi::Scenes
{
	class TriangleList;

	class OgreClassicRenderer :
		public Renderer
	{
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
	};
}

#endif
