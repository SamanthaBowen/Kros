#ifndef Kros_XrUi_Scenes_OgreClassicRenderer_hpp
#define Kros_XrUi_Scenes_OgreClassicRenderer_hpp

#include "Renderer.hpp"

namespace Kros::XrUi::Scenes
{
	class TriangleList;

	namespace detail::OgreClassic
	{
		class MaterialImpl;
		class TopologyImpl;
		class VertexBufferImpl;
		struct MeshImpl;
		struct ShaderImpl;
		struct GraphicsProgramImpl;
		class NodeImpl;
	}

	class OgreClassicRenderer :
		public Renderer
	{
		friend detail::OgreClassic::MeshImpl;
		friend detail::OgreClassic::GraphicsProgramImpl;
		friend detail::OgreClassic::NodeImpl;

		public:
			OgreClassicRenderer();
			~OgreClassicRenderer();

			virtual ImageHandle MakeImage(Image image, size_t targetMipmapCount) override final;

			virtual DynamicImageHandle MakeDynamicImage
			(
				ImageFormat format,
				bool writeOnly, bool isAttachable
			) override final;

			virtual RenderTargetHandle MakeRenderTarget(RenderTarget renderTarget) override final;
			virtual SamplerHandle MakeSampler() override final;
			virtual TopologyHandle MakeTopology(Topology topology) override final;
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;

			std::shared_ptr<detail::OgreClassic::MaterialImpl> GetImpl(MaterialHandle handle);
			std::shared_ptr<detail::OgreClassic::TopologyImpl> GetImpl(TopologyHandle handle);
			std::shared_ptr<detail::OgreClassic::VertexBufferImpl> GetImpl(VertexBufferHandle handle);
			std::shared_ptr<detail::OgreClassic::ShaderImpl> GetImpl(ShaderHandle handle);
			std::shared_ptr<detail::OgreClassic::GraphicsProgramImpl> GetImpl(GraphicsProgramHandle handle);
			detail::OgreClassic::NodeImpl* GetImpl(Node* node);

			virtual std::shared_ptr<VertexBufferImpl> MakeVertexBufferImpl(StructBuffer vertexBuffer) override final;
			virtual std::shared_ptr<MaterialImpl> MakeMaterialImpl(const Material& material) override final;
			virtual std::shared_ptr<MeshImpl> MakeMeshImpl(Mesh mesh) override final;
			virtual std::shared_ptr<MeshImpl> MakeDynamicMeshImpl() override final;
			virtual std::shared_ptr<ShaderImpl> MakeShaderImpl(GlslShader shader) override final;
			virtual std::shared_ptr<GraphicsProgramImpl> MakeGraphicsProgramImpl(GraphicsProgram graphicsProgram) override final;
			virtual std::unique_ptr<NodeImpl> MakeTreeNodeImpl(TreeNode* treeNode) override final;
			virtual std::unique_ptr<NodeImpl> MakeSceneImpl(Scene* scene) override final;
	};
}

#endif
