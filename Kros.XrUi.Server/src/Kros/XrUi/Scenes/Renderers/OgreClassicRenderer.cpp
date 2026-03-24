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

#include "OgreClassicRenderer.hpp"

#include <Kros/Utils/Casts.hpp>

#include <OgreRoot.h>
#include <OgreImage.h>
#include <OgreMesh.h>
#include <OgreMeshManager.h>
#include <OgreSubMesh.h>
#include <OgreRenderTexture.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgreHardwareBufferManager.h>
#include <OgreHardwarePixelBuffer.h>
#include <OgreGpuProgramManager.h>

#include "../RenderTarget.hpp"
#include "../Images/Image.hpp"
#include "../Images/detail/OgreInterop.hpp"
#include "../Meshes/Mesh.hpp"
#include "../Meshes/Topologies/Topology.hpp"

#include "detail/OgreClassic/TopologyImpl.hpp"
#include "detail/OgreClassic/VertexBufferImpl.hpp"
#include "detail/OgreClassic/MaterialImpl.hpp"
#include "detail/OgreClassic/MeshImpl.hpp"
#include "detail/OgreClassic/ShaderImpl.hpp"
#include "detail/OgreClassic/GraphicsProgramImpl.hpp"
#include "detail/OgreClassic/TreeNodeImpl.hpp"
#include "detail/OgreClassic/SceneImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

namespace
{
	const auto ResourceGroupName = "Kros XR UI - Ogre Classic Renderer Managed";

	void RemoveMesh(Ogre::Mesh* mesh)
	{
		Ogre::MeshManager::getSingleton().remove(mesh->getHandle());
	}

	void RemoveTexture(Ogre::Texture* texture)
	{
		Ogre::TextureManager::getSingleton().remove(texture->getHandle());
	}

	shared_ptr<Ogre::Mesh> Manage(shared_ptr<Ogre::Mesh>&& ogre)
	{
		return shared_ptr<Ogre::Mesh>(ogre.get(), RemoveMesh);
	}

	shared_ptr<Ogre::Texture> Manage(shared_ptr<Ogre::Texture>&& ogre)
	{
		// Ogre resource managers add a shared pointer to an internal list, so this should be safe.
		return shared_ptr<Ogre::Texture>(ogre.get(), RemoveTexture);
	}

	shared_ptr<Ogre::RenderTarget> Manage(Ogre::RenderTarget* ogre)
	{
		return
			shared_ptr<Ogre::RenderTarget>
			(
				ogre,
				[](auto obj) { Ogre::Root::getSingleton().getRenderSystem()->destroyRenderTarget(obj->getName()); }
			);
	}

	Ogre::GpuProgramType ToOgre(ShaderStage kros)
	{
		switch (kros)
		{
			case ShaderStage::Vertex:
				return Ogre::GpuProgramType::GPT_VERTEX_PROGRAM;
			case ShaderStage::TesselationControl:
				return Ogre::GpuProgramType::GPT_HULL_PROGRAM;
			case ShaderStage::TesselationEvaluation:
				return Ogre::GpuProgramType::GPT_DOMAIN_PROGRAM;
			case ShaderStage::Geometry:
				return Ogre::GpuProgramType::GPT_GEOMETRY_PROGRAM;
			case ShaderStage::Fragment:
				return Ogre::GpuProgramType::GPT_FRAGMENT_PROGRAM;
			case ShaderStage::Compute:
				return Ogre::GpuProgramType::GPT_COMPUTE_PROGRAM;
		}
	}
}

struct OgreClassicRenderer::Impl
{
	uint64_t TextureCount = 0;
	uint64_t MeshCount = 0;
	uint64_t RenderTargetCount = 0;
	uint64_t ShaderCount = 0;

	unordered_map<poly_any<Material>, shared_ptr<Ogre::Material>> MaterialsOgre;
	unordered_map<poly_any<Material>, weak_ptr<OgreClassic::MaterialImpl>> MaterialsImpls;

	shared_ptr<OgreClassic::MaterialImpl> GetMaterial(poly_any<Material> key);
	void RemoveMaterial(poly_any<Material> key);
};

shared_ptr<OgreClassic::MaterialImpl> OgreClassicRenderer::Impl::GetMaterial(poly_any<Material> key)
{
	const auto iter = MaterialsImpls.find(key);

	if (iter != MaterialsImpls.end())
		return iter->second.lock();
	else
	{
		auto materialOgre = key->GetForwardShadingMaterial().GetOgreMaterial();

		auto materialImpl =
			shared_ptr<OgreClassic::MaterialImpl>
			(
				new OgreClassic::MaterialImpl(materialOgre),
				[this, key](OgreClassic::MaterialImpl* ptr)
				{
					RemoveMaterial(key);
					delete ptr;
				}
			);

		MaterialsImpls.emplace(move(key), materialImpl);

		return materialImpl;
	}
}

void OgreClassicRenderer::Impl::RemoveMaterial(poly_any<Material> key)
{
	MaterialsImpls.erase(key);
	MaterialsOgre.erase(key);
}

OgreClassicRenderer::OgreClassicRenderer() :
	mImpl(make_unique<Impl>())
{
	Ogre::ResourceGroupManager::getSingleton().createResourceGroup(ResourceGroupName);
	Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup(ResourceGroupName);
}

OgreClassicRenderer::~OgreClassicRenderer()
{
}

namespace
{
	Ogre::TextureType ToOgre(ImageType kros)
	{
		switch (kros)
		{
			case ImageType::_1d:
				return Ogre::TextureType::TEX_TYPE_1D;
			case ImageType::_2d:
				return Ogre::TextureType::TEX_TYPE_2D;
			case ImageType::_3d:
				return Ogre::TextureType::TEX_TYPE_3D;
		}

		throw logic_error("Internal Kros Error: Not yet supported.");
	}
}

ImageHandle OgreClassicRenderer::MakeImage(Image image, size_t targetMipmapCount)
{
	const auto& format = image.GetFormat();
	const auto& shape = format.Shape;

	if (format.MipmapCount != 1)
		throw logic_error("Internal Kros Error: Images with mipmaps not yet supported.");

	Ogre::Image ogreImage
	(
		ToOgre(format.PixelFormat),
		shape.GetWidth(), shape.GetHeight(),
		shape.GetDepth(),
		(Ogre::uchar*)(image.GetPixelBuffer().GetData()),
		false
	);

	auto ogrePtr =
		Ogre::TextureManager::getSingleton().loadImage
		(
			"tex" + std::to_string(mImpl->TextureCount++),
			ResourceGroupName,
			ogreImage,
			ToOgre(shape.Type),
			targetMipmapCount - 1
			// TODO: gamma, preferredFormat, hwGammaCorrection
		);

	return ImageHandle(Manage(move(ogrePtr)));
}

DynamicImageHandle OgreClassicRenderer::MakeDynamicImage(ImageFormat format, bool writeOnly, bool isAttachable)
{
	const auto& shape = format.Shape;

	Ogre::TextureUsage textureUsage;

	textureUsage = writeOnly ? Ogre::TU_DYNAMIC_WRITE_ONLY : Ogre::TU_DYNAMIC;
	
	if (isAttachable)
		textureUsage = Ogre::TextureUsage(textureUsage | Ogre::TU_RENDERTARGET);

	auto ogrePtr =
		Ogre::TextureManager::getSingleton().createManual
		(
			"tex" + std::to_string(mImpl->TextureCount++),
			ResourceGroupName,
			ToOgre(shape.Type),
			shape.GetWidth(), shape.GetHeight(), shape.GetDepth(),
			format.MipmapCount - 1,
			ToOgre(format.PixelFormat),
			textureUsage
		);

	return DynamicImageHandle(Manage(move(ogrePtr)));
}

shared_ptr<MaterialImpl> OgreClassicRenderer::MakeMaterialImpl(const Material& material)
{
	return mImpl->GetMaterial(material);
}

shared_ptr<MeshImpl> OgreClassicRenderer::MakeMeshImpl(Mesh mesh)
{
	auto ogrePtr =
		Ogre::MeshManager::getSingleton().createManual
		(
			"mes" + std::to_string(mImpl->MeshCount++),
			ResourceGroupName
		);

	auto impl = make_shared<OgreClassic::MeshImpl>(this, Manage(move(ogrePtr)));
	impl->Set(move(mesh));

	return impl;
}

shared_ptr<MeshImpl> OgreClassicRenderer::MakeDynamicMeshImpl()
{
	auto ogrePtr =
		Ogre::MeshManager::getSingleton().createManual
		(
			"mes" + std::to_string(mImpl->MeshCount++),
			ResourceGroupName
		);

	auto impl = make_shared<OgreClassic::MeshImpl>(this, Manage(move(ogrePtr)));

	return impl;
}

RenderTargetHandle OgreClassicRenderer::MakeRenderTarget(RenderTarget renderTarget)
{
	auto ogrePtr =
		Ogre::Root::getSingleton().getRenderSystem()->createMultiRenderTarget
		(
			"ret" + std::to_string(mImpl->RenderTargetCount++)
		);

	ogrePtr->setAutoUpdated(false);

	ogrePtr->bindSurface
	(
		0,
		GetImageImpl<Ogre::Texture>(move(renderTarget.ColorAttachment))->getBuffer()->getRenderTarget()
	);

	//for (size_t i = 0; i < attachments.size(); ++i)
	//	ogrePtr->bindSurface(i, move(attachments.at(i)).GetOgre()->getBuffer()->getRenderTarget());

	return Manage(move(ogrePtr));
}

SamplerHandle OgreClassicRenderer::MakeSampler()
{
	auto ogrePtr = Ogre::TextureManager::getSingleton().createSampler();

	return SamplerHandle(move(ogrePtr));
}

TopologyHandle OgreClassicRenderer::MakeTopology(Topology topology)
{
	shared_ptr<OgreClassic::TopologyImpl> impl;

	switch (topology.GetIndexing())
	{
		case Topology::Indexing::Unindexed:
			impl = make_shared<OgreClassic::VertexTopologyImpl>(move(topology));
			break;
		case Topology::Indexing::Hybrid:
			throw logic_error("This renderer does not support hybrid index-vertex buffers.");
		case Topology::Indexing::PurelyIndexed:
			impl = make_shared<OgreClassic::IndexTopologyImpl>(move(topology));
			break;
	}

	return MakeTopologyImpl(move(impl));
}

shared_ptr<VertexBufferImpl> OgreClassicRenderer::MakeVertexBufferImpl(StructBuffer vertexBuffer)
{
	return make_shared<OgreClassic::VertexBufferImpl>(move(vertexBuffer));
}

shared_ptr<ShaderImpl> OgreClassicRenderer::MakeShaderImpl(GlslShader shader)
{
	auto ogre =
		Ogre::GpuProgramManager::getSingleton().createProgram
		(
			"shd" + std::to_string(mImpl->ShaderCount++), ResourceGroupName,
			"glsl", ToOgre(shader.Stage)
		);

	ogre->setSource(shader.Code);
	ogre->load();

	if (ogre->hasCompileError())
		throw logic_error("Shader compile error.");

	return make_shared<OgreClassic::ShaderImpl>(move(ogre));
}

shared_ptr<GraphicsProgramImpl> OgreClassicRenderer::MakeGraphicsProgramImpl(GraphicsProgram graphicsProgram)
{
	return make_shared<OgreClassic::GraphicsProgramImpl>(this, move(graphicsProgram));
}

unique_ptr<NodeImpl> OgreClassicRenderer::MakeTreeNodeImpl(TreeNode* treeNode)
{
	return make_unique<OgreClassic::TreeNodeImpl>(this, treeNode);
}

unique_ptr<NodeImpl> OgreClassicRenderer::MakeSceneImpl(Scene* scene)
{
	return make_unique<OgreClassic::SceneImpl>(this, scene);
}

shared_ptr<OgreClassic::MaterialImpl> OgreClassicRenderer::GetImpl(MaterialHandle handle)
{
	return checked_dynamic_pointer_cast<OgreClassic::MaterialImpl>(Renderer::GetImpl(move(handle)));
}

shared_ptr<OgreClassic::TopologyImpl> OgreClassicRenderer::GetImpl(TopologyHandle handle)
{
	// TODO: TopologyImpl base class and checked_dynamic_pointer_cast
	return static_pointer_cast<OgreClassic::TopologyImpl>(Renderer::GetImpl(move(handle)));
}

shared_ptr<OgreClassic::VertexBufferImpl> OgreClassicRenderer::GetImpl(VertexBufferHandle handle)
{
	return checked_dynamic_pointer_cast<OgreClassic::VertexBufferImpl>(Renderer::GetImpl(move(handle)));
}

shared_ptr<OgreClassic::ShaderImpl> OgreClassicRenderer::GetImpl(ShaderHandle handle)
{
	return nullable_checked_dynamic_pointer_cast<OgreClassic::ShaderImpl>(Renderer::GetImpl(move(handle)));
}

shared_ptr<OgreClassic::GraphicsProgramImpl> OgreClassicRenderer::GetImpl(GraphicsProgramHandle handle)
{
	return checked_dynamic_pointer_cast<OgreClassic::GraphicsProgramImpl>(Renderer::GetImpl(move(handle)));
}

OgreClassic::NodeImpl* OgreClassicRenderer::GetImpl(Node* node)
{
	return checked_dynamic_cast<OgreClassic::NodeImpl*>(Renderer::GetImpl(node));
}
