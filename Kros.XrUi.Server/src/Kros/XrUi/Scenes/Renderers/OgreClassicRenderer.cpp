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

#include "detail/OgreClassicTopologyImpl.hpp"
#include "detail/OgreClassicVertexBufferImpl.hpp"
#include "detail/OgreClassicShaderImpl.hpp"
#include "detail/OgreClassicGraphicsProgramImpl.hpp"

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

	OgreClassicBounds AddSubmesh(OgreClassicRenderer* renderer, Ogre::Mesh* ogreMesh, Submesh&& submesh);
};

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

OgreClassicBounds OgreClassicRenderer::Impl::AddSubmesh(OgreClassicRenderer* renderer, Ogre::Mesh* ogreMesh, Submesh&& submesh)
{
	auto ogre = ogreMesh->createSubMesh();
	auto topologyImpl = renderer->GetImpl(move(submesh.GetTopology()));
	auto vertexBuffers = submesh.GetVertexBuffers();

	// TODO: MaterialHandle?
	if (auto material = move(submesh.GetMaterial()))
		ogre->setMaterial(move(material)->GetOgreMaterial());
	else
		ogre->setMaterial(nullptr);

	ogre->useSharedVertices = false;
	ogre->operationType = topologyImpl->Type;

	vector<const OgreClassicVertexBufferImpl*> vertexBufferImpls;

	// OGRE seems to take ownership, so we don't need to delete the vertex data ourselves later.
	ogre->vertexData = new Ogre::VertexData();

	auto& ogreVertexDeclaration = ogre->vertexData->vertexDeclaration;

	if (auto topologyIndexes = dynamic_pointer_cast<OgreClassicIndexTopologyImpl>(topologyImpl))
	{
		ogre->indexData->indexBuffer = move(topologyIndexes->Buffer);
		ogre->indexData->indexCount = ogre->indexData->indexBuffer->getNumIndexes();
		ogre->indexData->indexStart = 0;

		for (auto& vertexBuffer : vertexBuffers)
			vertexBufferImpls.push_back(renderer->GetImpl(move(vertexBuffer)).get());
	}
	else if (auto topologyVertexes = dynamic_pointer_cast<OgreClassicVertexTopologyImpl>(topologyImpl))
	{
		if (vertexBuffers.size() > 0)
			throw logic_error("Combined vertex topology and vertex buffers not supported.");

		vertexBufferImpls.push_back(&(topologyVertexes->VertexBuffer));
	}
	else
		throw logic_error("Invalid Topology");

	optional<OgreClassicBounds> bounds;

	for (size_t i = 0; i < vertexBuffers.size(); ++i)
	{
		for (const auto& e : vertexBufferImpls[i]->Elements)
			ogreVertexDeclaration->addElement(i, e.Offset, e.Type, e.Semantic);

		ogre->vertexData->vertexBufferBinding->setBinding(i, vertexBufferImpls[i]->Buffer);

		if (vertexBufferImpls[i]->Bounds)
			bounds = vertexBufferImpls[i]->Bounds;
	}

	if (bounds)
		return *bounds;
	else
		return OgreClassicBounds::Infinity;
}

MeshHandle OgreClassicRenderer::MakeMesh(Mesh mesh)
{
	auto ogrePtr =
		Ogre::MeshManager::getSingleton().createManual
		(
			"mes" + std::to_string(mImpl->MeshCount++),
			ResourceGroupName
		);

	OgreClassicBounds bounds = OgreClassicBounds::Zero;

	for (auto& submesh : mesh.Submeshes)
		bounds.Merge(mImpl->AddSubmesh(this, ogrePtr.get(), move(submesh)));

	ogrePtr->_setBounds(bounds.Box);
	ogrePtr->_setBoundingSphereRadius(bounds.Radius);

	return Manage(move(ogrePtr));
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
	shared_ptr<OgreClassicTopologyImpl> impl;

	switch (topology.GetIndexing())
	{
		case Topology::Indexing::Unindexed:
			impl = make_shared<OgreClassicVertexTopologyImpl>(move(topology));
			break;
		case Topology::Indexing::Hybrid:
			throw logic_error("This renderer does not support hybrid index-vertex buffers.");
		case Topology::Indexing::PurelyIndexed:
			impl = make_shared<OgreClassicIndexTopologyImpl>(move(topology));
			break;
	}

	return MakeTopologyImpl(move(impl));
}

VertexBufferHandle OgreClassicRenderer::MakeVertexBuffer(StructBuffer vertexBuffer)
{
	return MakeVertexBufferImpl(make_shared<OgreClassicVertexBufferImpl>(move(vertexBuffer)));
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

	return make_shared<OgreClassicShaderImpl>(move(ogre));
}

shared_ptr<GraphicsProgramImpl> OgreClassicRenderer::MakeGraphicsProgramImpl(GraphicsProgram graphicsProgram)
{
	return make_shared<OgreClassicGraphicsProgramImpl>(this, move(graphicsProgram));
}

shared_ptr<OgreClassicTopologyImpl> OgreClassicRenderer::GetImpl(TopologyHandle handle)
{
	// TODO: TopologyImpl base class and checked_dynamic_pointer_cast
	return static_pointer_cast<OgreClassicTopologyImpl>(Renderer::GetImpl(move(handle)));
}

shared_ptr<OgreClassicVertexBufferImpl> OgreClassicRenderer::GetImpl(VertexBufferHandle handle)
{
	// TODO: VertexBufferImpl base class and checked_dynamic_pointer_cast
	return static_pointer_cast<OgreClassicVertexBufferImpl>(Renderer::GetImpl(move(handle)));
}

shared_ptr<OgreClassicShaderImpl> OgreClassicRenderer::GetImpl(ShaderHandle handle)
{
	return nullable_checked_dynamic_pointer_cast<OgreClassicShaderImpl>(Renderer::GetImpl(move(handle)));
}

shared_ptr<OgreClassicGraphicsProgramImpl> OgreClassicRenderer::GetImpl(GraphicsProgramHandle handle)
{
	return checked_dynamic_pointer_cast<OgreClassicGraphicsProgramImpl>(Renderer::GetImpl(move(handle)));
}
