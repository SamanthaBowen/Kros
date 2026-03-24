/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Scenes_Renderer_hpp
#define Kros_XrUi_Scenes_Renderer_hpp

#include <memory>

#include "../RenderTarget.hpp"
#include "../RenderTargetHandle.hpp"
#include "../SamplerHandle.hpp"
#include "../Images/ImageHandle.hpp"
#include "../Materials/Material.hpp"
#include "../Materials/MaterialHandle.hpp"

#include "../Meshes/MeshHandle.hpp"
#include "../Meshes/VertexBufferHandle.hpp"
#include "../Meshes/Topologies/Topology.hpp"
#include "../Meshes/Topologies/TopologyHandle.hpp"

#include "../Nodes/Node.hpp"

#include "../Shaders/GlslShader.hpp"
#include "../Shaders/ShaderHandle.hpp"
#include "../Shaders/GraphicsProgram.hpp"
#include "../Shaders/GraphicsProgramHandle.hpp"

namespace Kros::XrUi::Scenes
{
	struct Mesh;
	struct RenderTarget;

	class TreeNode;
	class Scene;

	class Renderer
	{
		friend TreeNode;
		friend Scene;

		public:
			static Renderer* GetInstance();
			static void SetInstance(std::unique_ptr<Renderer> instance);

			virtual ~Renderer() = default;

			virtual ImageHandle MakeImage(Image image, size_t targetMipmapCount = 1) = 0;

			virtual DynamicImageHandle MakeDynamicImage
			(
				ImageFormat format,
				bool writeOnly = false, bool isAttachable = false
			) = 0;

			DynamicImageHandle MakeDynamicImage2d
			(
				size_t width, size_t height, StructFormat pixelFormat,
				bool writeOnly = false, bool isAttachable = false
			);

			MaterialHandle MakeMaterial(const Material& material);

			virtual TopologyHandle MakeTopology(Topology topology) = 0;
			VertexBufferHandle MakeVertexBuffer(StructBuffer vertexBuffer);
			MeshHandle MakeMesh(Mesh mesh);
			DynamicMeshHandle MakeDynamicMesh();

			virtual RenderTargetHandle MakeRenderTarget(RenderTarget renderTarget) = 0;
			RenderTargetHandle MakeRenderTarget(DynamicImageHandle image);

			virtual SamplerHandle MakeSampler() = 0;
			SamplerHandle MakeSampler(Sampler sampler);

			template <typename T>
			VertexBufferHandle MakeVertexBuffer(Utils::array_view<T> vertexes);

			ShaderHandle MakeShader(GlslShader shader);
			GraphicsProgramHandle MakeGraphicsProgram(GraphicsProgram graphicsProgram);
		protected:
			template <typename T = void>
			std::shared_ptr<T> GetImageImpl(ImageHandle handle);

			std::shared_ptr<MaterialImpl> GetImpl(MaterialHandle handle);
			std::shared_ptr<void> GetImpl(TopologyHandle handle);
			std::shared_ptr<VertexBufferImpl> GetImpl(VertexBufferHandle handle);
			std::shared_ptr<ShaderImpl> GetImpl(ShaderHandle handle);
			std::shared_ptr<GraphicsProgramImpl> GetImpl(GraphicsProgramHandle handle);

			NodeImpl* GetImpl(Node* node);

			TopologyHandle MakeTopologyImpl(std::shared_ptr<void> impl);
			
			virtual std::shared_ptr<VertexBufferImpl> MakeVertexBufferImpl(StructBuffer vertexBuffer) = 0;
			virtual std::shared_ptr<MaterialImpl> MakeMaterialImpl(const Material& material) = 0;
			virtual std::shared_ptr<MeshImpl> MakeMeshImpl(Mesh mesh) = 0;
			virtual std::shared_ptr<MeshImpl> MakeDynamicMeshImpl() = 0;
			virtual std::shared_ptr<ShaderImpl> MakeShaderImpl(GlslShader shader) = 0;
			virtual std::shared_ptr<GraphicsProgramImpl> MakeGraphicsProgramImpl(GraphicsProgram graphicsProgram) = 0;
		private:
			static std::unique_ptr<Renderer> sInstance;

			virtual std::unique_ptr<NodeImpl> MakeTreeNodeImpl(TreeNode* treeNode) = 0;
			virtual std::unique_ptr<NodeImpl> MakeSceneImpl(Scene* treeNode) = 0;

			std::shared_ptr<void> GetImplVoid(ImageHandle handle);
	};

	template <typename T>
	inline std::shared_ptr<T> Renderer::GetImageImpl(ImageHandle handle)
	{
		return std::static_pointer_cast<T>(GetImplVoid(std::move(handle)));
	}

	inline DynamicImageHandle Renderer::MakeDynamicImage2d
	(
		size_t width, size_t height, StructFormat pixelFormat,
		bool writeOnly, bool isAttachable
	)
	{
		return MakeDynamicImage(Image2dFormat { pixelFormat, { width, height } }, writeOnly, isAttachable);
	}

	inline RenderTargetHandle Renderer::MakeRenderTarget(DynamicImageHandle image)
	{
		return MakeRenderTarget(RenderTarget{ { image } });
	}

	inline SamplerHandle Renderer::MakeSampler(Sampler sampler)
	{
		auto handle = MakeSampler();
		*handle = std::move(sampler);

		return handle;
	}

	template <typename T>
	inline VertexBufferHandle Renderer::MakeVertexBuffer(Utils::array_view<T> vertexes)
	{
		StructBuffer buffer(ElementTraits<T>::GetFormat(), vertexes.size());

		std::copy(vertexes.begin(), vertexes.end(), buffer.GetView<T>().begin());
		return MakeVertexBuffer(std::move(buffer));
	}
}

#endif
