#ifdef UNICORN_WITH_OPENVR

#include "OpenvrRenderModel.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>

#include <openvr.h>

#include <OgreEntity.h>
#include <OgreHardwareIndexBuffer.h>
#include <OgreHardwarePixelBuffer.h>
#include <OgreHardwareVertexBuffer.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreMeshManager.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTechnique.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>

#include "../OpenvrViewer.hpp"
#include "Convert.hpp"
#include "OpenvrTrackedEntity.hpp"
#include "OpenvrController.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Math;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Viewers::Openvr;

namespace
{
	template <typename T>
	constexpr T sqr(T x)
	{
		return x*x;
	}

	shared_ptr<Ogre::Material> LoadRenderModelTexture(vr::TextureID_t textureId)
	{
		auto openvrRenderModels = vr::VRRenderModels();
		vr::RenderModel_TextureMap_t *openvrTexture;
		vr::EVRRenderModelError renderModelError;

		while
		(
			(renderModelError = openvrRenderModels->LoadTexture_Async(textureId, &openvrTexture))
				== vr::EVRRenderModelError::VRRenderModelError_Loading
		)
			;

		if (renderModelError == vr::EVRRenderModelError::VRRenderModelError_None)
		{
			auto width = openvrTexture->unWidth;
			auto height = openvrTexture->unHeight;

			Ogre::TexturePtr ogreTexture =
				Ogre::TextureManager::getSingleton().createManual
				(
					"Openvr_Texture_" + std::to_string(textureId), Theme::ResourceGroupName,
					Ogre::TextureType::TEX_TYPE_2D,
					width, height,
					0,
					Ogre::PixelFormat::PF_A8B8G8R8,
					Ogre::TextureUsage::TU_DEFAULT
				);

			Ogre::HardwarePixelBufferSharedPtr pixelBuffer = ogreTexture->getBuffer();

			pixelBuffer->lock(Ogre::HardwareBuffer::HBL_NORMAL);
			const Ogre::PixelBox &pixelBox = pixelBuffer->getCurrentLock();

			const auto pixelSize = Ogre::PixelUtil::getNumElemBytes(pixelBox.format);
			uint8_t *dest = static_cast<uint8_t*>(pixelBox.data);

			for (decltype(height) row = 0; row < height; ++row)
			{
				memcpy(dest, openvrTexture->rubTextureMapData + (row * width * pixelSize), width * pixelSize);
				dest += pixelBox.rowPitch * pixelSize;
			}

			pixelBuffer->unlock();

			Ogre::MaterialPtr material =
				Ogre::MaterialManager::getSingleton().create
				(
					"Openvr_Material_" + std::to_string(textureId), Theme::ResourceGroupName
				);

			auto p0 = material->getTechnique(0)->getPass(0);

			p0->setVertexProgram("TrackedDevice_v");
			p0->setFragmentProgram("TrackedDevice_f");
			p0->createTextureUnitState("Openvr_Texture_" + std::to_string(textureId));

			openvrRenderModels->FreeTexture(openvrTexture);

			return move(material);
		}

		return nullptr;
	}

	Ogre::MaterialPtr GetRenderModelMaterial(vr::TextureID_t textureId)
	{
		Ogre::MaterialPtr material =
			Ogre::MaterialManager::getSingleton().getByName
			(
				"Openvr_Material_" + std::to_string(textureId), Theme::ResourceGroupName
			);

		if (material)
			return material;
		else
			return LoadRenderModelTexture(textureId);
	}

	void LoadRenderModel(Ogre::Mesh &mesh, const string &renderModelName)
	{
		auto openvrRenderModels = vr::VRRenderModels();
		vr::RenderModel_t *renderModel;
		vr::EVRRenderModelError renderModelError;

		while
		(
			(renderModelError = openvrRenderModels->LoadRenderModel_Async(renderModelName.c_str(), &renderModel))
				== vr::EVRRenderModelError::VRRenderModelError_Loading
		)
			;

		if (renderModelError == vr::EVRRenderModelError::VRRenderModelError_None)
		{
			auto &ogreHardwareBufferManager = Ogre::HardwareBufferManager::getSingleton();
			Ogre::SubMesh *subMesh = mesh.createSubMesh();

			mesh.sharedVertexData = new Ogre::VertexData();
			mesh.sharedVertexData->vertexCount = renderModel->unVertexCount;

			Ogre::VertexDeclaration *vertexDecl = mesh.sharedVertexData->vertexDeclaration;

			size_t offset = 0;
			vertexDecl->addElement(0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION);
			offset += sizeof(renderModel->rVertexData[0].vPosition);
			vertexDecl->addElement(0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL);
			offset += sizeof(renderModel->rVertexData[0].vNormal);
			vertexDecl->addElement(0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES);
			offset += sizeof(renderModel->rVertexData[0].rfTextureCoord);

			Ogre::HardwareVertexBufferSharedPtr vertexBuffer =
				ogreHardwareBufferManager.createVertexBuffer
				(
					offset, mesh.sharedVertexData->vertexCount,
					Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY
				);
			vertexBuffer->writeData(0, vertexBuffer->getSizeInBytes(), renderModel->rVertexData, true);

			Ogre::VertexBufferBinding *vertexBufferBinding = mesh.sharedVertexData->vertexBufferBinding;
			vertexBufferBinding->setBinding(0, vertexBuffer);

			subMesh->indexData->indexStart = 0;
			subMesh->indexData->indexCount = 3 * renderModel->unTriangleCount;

			Ogre::HardwareIndexBufferSharedPtr indexBuffer =
				ogreHardwareBufferManager.createIndexBuffer
				(
					Ogre::HardwareIndexBuffer::IndexType::IT_16BIT, subMesh->indexData->indexCount,
					Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY
				);
			indexBuffer->writeData(0, indexBuffer->getSizeInBytes(), renderModel->rIndexData, true);

			subMesh->indexData->indexBuffer = indexBuffer;

			Ogre::Real minX = numeric_limits<Ogre::Real>::max();
			Ogre::Real minY = numeric_limits<Ogre::Real>::max();
			Ogre::Real minZ = numeric_limits<Ogre::Real>::max();
			Ogre::Real maxX = numeric_limits<Ogre::Real>::lowest();
			Ogre::Real maxY = numeric_limits<Ogre::Real>::lowest();
			Ogre::Real maxZ = numeric_limits<Ogre::Real>::lowest();
			Ogre::Real radius = 0;

			for (decltype(renderModel->unVertexCount) vertexI = 0; vertexI < renderModel->unVertexCount; ++vertexI)
			{
				const auto &vertex = renderModel->rVertexData[vertexI];

				minX = min<Ogre::Real>(minX, vertex.vPosition.v[0]);
				minY = min<Ogre::Real>(minY, vertex.vPosition.v[1]);
				minZ = min<Ogre::Real>(minZ, vertex.vPosition.v[2]);
				maxX = max<Ogre::Real>(maxX, vertex.vPosition.v[0]);
				maxY = max<Ogre::Real>(maxY, vertex.vPosition.v[1]);
				maxZ = max<Ogre::Real>(maxZ, vertex.vPosition.v[2]);
				radius = max(radius, mag(vec<Ogre::Real, 3>{vertex.vPosition.v[0], vertex.vPosition.v[1], vertex.vPosition.v[2]}));
			}

			mesh._setBounds(Ogre::AxisAlignedBox(minX, minY, minZ, maxX, maxY, maxZ));
			mesh._setBoundingSphereRadius(radius);

			GetRenderModelMaterial(renderModel->diffuseTextureId);
			subMesh->setMaterialName("Openvr_Material_" + std::to_string(renderModel->diffuseTextureId));

			mesh.load();
			openvrRenderModels->FreeRenderModel(renderModel);
		}
	}

	Ogre::MeshPtr GetRenderModelMesh(const string &renderModelName)
	{
		auto &ogreMeshManager = Ogre::MeshManager::getSingleton();
		Ogre::MeshPtr mesh =
			ogreMeshManager.getByName
			(
				"Openvr_Mesh_" + renderModelName,
				Theme::ResourceGroupName
			);

		if (!mesh)
		{
			mesh =
				ogreMeshManager.createManual
				(
					"Openvr_Mesh_" + renderModelName,
					Theme::ResourceGroupName
				);

			LoadRenderModel(*mesh, renderModelName);
		}

		return mesh;
	}
}

OpenvrRenderModel::OpenvrRenderModel(OpenvrTrackedEntity *trackedEntity, const string &renderModelName, const optional<string> &componentName) :
	Entity("Openvr Render Model"),
	mIsAutoVisibility(true),
	mTrackedEntity(trackedEntity),
	mRenderModelName(move(renderModelName)),
	mComponentName(move(componentName)),
	mTextureId(-1),
	mOgreInner(),
	mOgreEntity(nullptr)
{
	auto openvrRenderModels = vr::VRRenderModels();

	if (mComponentName)
	{
		auto rcLength = openvrRenderModels->GetComponentRenderModelName(mRenderModelName.c_str(), mComponentName->c_str(), nullptr, 0);

		if (rcLength > 0)
		{
			unique_ptr<char[]> rcBuffer(new char[rcLength]());
			openvrRenderModels->GetComponentRenderModelName(mRenderModelName.c_str(), mComponentName->c_str(), rcBuffer.get(), rcLength);
			mComponentRenderModelName = string(rcBuffer.get(), rcLength - 1);
		}
	}
	else
		mComponentRenderModelName = mRenderModelName;

	InitializeOgre();
}

void OpenvrRenderModel::InitializeOgre()
{
	const auto sceneNode = GetSceneNode();

	mOgreInner = sceneNode->createChildSceneNode();
	mOgreEntity = sceneNode->getCreator()->createEntity(GetRenderModelMesh(mComponentRenderModelName));

	if (mTextureId >= 0)
	{
		if (auto material = GetRenderModelMaterial(mTextureId))
			mOgreEntity->setMaterial(material);
	}

	mOgreInner->attachObject(mOgreEntity);
}

bool OpenvrRenderModel::GetIsAutoVisibility() const
{
	return mIsAutoVisibility;
}

void OpenvrRenderModel::SetIsAutoVisibility(bool isAutoVisibility)
{
	mIsAutoVisibility = isAutoVisibility;
}

int32_t OpenvrRenderModel::GetTextureId()
{
	return mTextureId;
}

void OpenvrRenderModel::SetTextureId(int32_t textureId)
{
	const auto ogreInner = GetOgreInnerSceneNode();

	mTextureId = textureId;

	if (mOgreEntity)
	{
		Ogre::MaterialPtr material;

		if (mTextureId >= 0 && (material = GetRenderModelMaterial(mTextureId)))
			mOgreEntity->setMaterial(material);
		else
		{
			ogreInner->removeAndDestroyAllChildren();
			mOgreEntity = mOgreInner->getCreator()->createEntity(GetRenderModelMesh(mComponentRenderModelName));
			ogreInner->attachObject(mOgreEntity);
			// TODO: Easier management of internal OGRE entities.
			// TODO: mOgreEntity->setVisible(this->GetCalcuatedVisible());
		}
	}
}

void OpenvrRenderModel::Update()
{
	if (mComponentName)
	{
		auto openvrRenderModels = vr::VRRenderModels();
		vr::RenderModel_ComponentState_t componentState;
		vr::VRControllerState_t controllerState;
		vr::RenderModel_ControllerMode_State_t controllerModeState;

		controllerModeState.bScrollWheelVisible = false;

		if (auto trackedEntity = mTrackedEntity)
		{
			if (auto viewer = trackedEntity->mViewer)
				viewer->mOpenvrSystem->GetControllerState(trackedEntity->mIndex, &controllerState, sizeof(controllerState));
		}

		openvrRenderModels->GetComponentState
		(
			mRenderModelName.c_str(), mComponentName->c_str(),
			&controllerState, &controllerModeState,
			&componentState
		);

		if (mIsAutoVisibility)
			SetSpecifiedIsPresented(componentState.uProperties & vr::EVRComponentProperty::VRComponentProperty_IsVisible);

		const mat<double, 3, 4> localMatrix = ToBoostQvm(componentState.mTrackingToComponentLocal) * convert_to<mat<double, 4, 4>>(roty_quat<double>(pi));
		SetPose(ToXrPose(localMatrix));
		const auto ogreLocalMatrix = ToOgre(localMatrix);

		const auto ogreInner = GetOgreInnerSceneNode();

		if (mOgreEntity)
		{
			auto ogreModelMatrix = ogreLocalMatrix.inverse() * ToOgre(componentState.mTrackingToComponentRenderModel);
			auto ogreModelPosition = ogreModelMatrix.getTrans();
			auto ogreModelOrientation = ogreModelMatrix.extractQuaternion();

			ogreInner->setPosition(ogreModelPosition);
			ogreInner->setOrientation(ogreModelOrientation);
		}
	}
}

locked_ptr<Ogre::SceneNode> OpenvrRenderModel::GetOgreInnerSceneNode()
{
	return locked_ptr(GetSceneNode(), mOgreInner);
}

#endif // #ifdef UNICORN_WITH_OPENVR
