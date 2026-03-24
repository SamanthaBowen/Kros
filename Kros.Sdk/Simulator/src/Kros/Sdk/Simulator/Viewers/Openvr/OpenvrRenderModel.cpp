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

#ifdef KROS_WITH_OPENVR

#include "OpenvrRenderModel.hpp"

#include <boost/qvm/mat_operations.hpp>
#include <Kros/Utils/Math/Constants.hpp>

#include <openvr.h>

#include <Kros/XrUi/detail/Theme.hpp>
#include <Kros/XrUi/Scenes/Elements/ElementTraits.hpp>
#include <Kros/XrUi/Scenes/Materials/UnlitTextureMaterial.hpp>
#include <Kros/XrUi/Scenes/Meshes/Mesh.hpp>
#include <Kros/XrUi/Scenes/Meshes/Topologies/VertexIndex.hpp>
#include <Kros/XrUi/Scenes/Renderers/Renderer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "../OpenvrViewer.hpp"
#include "Convert.hpp"
#include "OpenvrTrackedEntity.hpp"
#include "OpenvrController.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Utils::Math;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Viewers::Openvr;

namespace
{
	template <typename T>
	constexpr T sqr(T x)
	{
		return x*x;
	}

	struct Abgr
	{
		normalized_uint8 Alpha, Blue, Green, Red;
	};
}

template <>
struct Scenes::StructTraits<Abgr>
{
	static inline const array<StructFormatField, 4> Fields =
		{
			StructFormatField { Attribute::Alpha, &Abgr::Alpha },
			StructFormatField { Attribute::Blue, &Abgr::Blue },
			StructFormatField { Attribute::Green, &Abgr::Green },
			StructFormatField { Attribute::Red, &Abgr::Red }
		};
};

template <>
struct StructTraits<vr::HmdVector3_t>
{
	inline static const std::array<StructFormatField, 3> Fields
	{
		StructFormatField { offset_of(&vr::HmdVector3_t::v, 0), Attribute::X, ElementTraits<decay_t<decltype(declval<vr::HmdVector3_t>().v[0])>>::GetFormat() },
		StructFormatField { offset_of(&vr::HmdVector3_t::v, 1), Attribute::Y, ElementTraits<decay_t<decltype(declval<vr::HmdVector3_t>().v[1])>>::GetFormat() },
		StructFormatField { offset_of(&vr::HmdVector3_t::v, 2), Attribute::Z, ElementTraits<decay_t<decltype(declval<vr::HmdVector3_t>().v[2])>>::GetFormat() }
	};
};

template <>
struct Scenes::StructTraits<vr::RenderModel_Vertex_t>
{
	static inline const array<StructFormatField, 3> Fields
	{
		StructFormatField { Attribute::Position, &vr::RenderModel_Vertex_t::vPosition },
		StructFormatField { Attribute::Normal, &vr::RenderModel_Vertex_t::vNormal },
		StructFormatField { Attribute::TexturePoint, &vr::RenderModel_Vertex_t::rfTextureCoord },
	};
};

namespace
{
	poly_any<Material> LoadRenderModelMaterial(vr::TextureID_t textureId)
	{
		if (textureId < 0)
			return poly_any<Material>();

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

			Image2d image(ElementTraits<Abgr>::GetFormat(), width, height);

			static_assert(sizeof(Abgr) == 4 * sizeof(uint8_t));
			memcpy(image.GetPixelBuffer().GetView<Abgr>().data(), openvrTexture->rubTextureMapData, width * height * sizeof(Abgr));

			return UnlitTextureMaterial(Renderer::GetInstance()->MakeImage(move(image)), CompositionState::Opaque);
		}

		return poly_any<Material>();
	}

	poly_any<Material> GetRenderModelMaterial(vr::TextureID_t textureId)
	{
		static unordered_map<vr::TextureID_t, poly_any<Material>> gMaterials;

		if (gMaterials.count(textureId))
			return gMaterials.at(textureId);
		else
			return gMaterials.emplace(textureId, LoadRenderModelMaterial(textureId)).first->second;
	}

	MeshHandle LoadRenderModel(const string &renderModelName)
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
			const auto renderer = Renderer::GetInstance();

			array_view<vr::RenderModel_Vertex_t> vertexes(renderModel->rVertexData, renderModel->unVertexCount);
			auto vertexBuffer = renderer->MakeVertexBuffer(vertexes);

			TopologyHandle topology;
			{
				array_view<uint16_t> trianglePoints(renderModel->rIndexData, 3 * renderModel->unTriangleCount);
				TriangleList triangles(ElementTraits<VertexIndex16>::GetFormat(), renderModel->unTriangleCount);
				copy(trianglePoints.begin(), trianglePoints.end(), triangles.GetPointBuffer().GetView<int16_t>().begin());
				topology = renderer->MakeTopology(move(triangles));
			}

			openvrRenderModels->FreeRenderModel(renderModel);

			Mesh mesh;
			mesh.Submeshes.emplace_back(GetRenderModelMaterial(renderModel->diffuseTextureId), topology, vertexBuffer);

			return renderer->MakeMesh(mesh);
		}
		else
			return nullptr;
	}

	MeshHandle GetRenderModelMesh(const string &renderModelName)
	{
		static MeshHandle mesh = LoadRenderModel(renderModelName);

		return mesh;
	}
}

OpenvrRenderModel::OpenvrRenderModel(OpenvrTrackedEntity *trackedEntity, const string &renderModelName, const optional<string> &componentName) :
	Entity("Openvr Render Model"),
	mIsAutoVisibility(true),
	mTrackedEntity(trackedEntity),
	mRenderModelName(move(renderModelName)),
	mComponentName(move(componentName)),
	mTextureId(-1)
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

	InitializeMesh();
}

void OpenvrRenderModel::InitializeMesh()
{
	mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(GetRenderModelMesh(mComponentRenderModelName)));

	if (auto material = GetRenderModelMaterial(mTextureId))
		mMeshInstance->SetMaterial(move(material));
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
	mTextureId = textureId;

	if (mMeshInstance)
	{
		if (auto material = GetRenderModelMaterial(mTextureId))
			mMeshInstance->SetMaterial(move(material));
		else
			mMeshInstance->ResetMaterials();
	}
}

namespace
{
	mat<double, 4, 4> FromAffine(const mat<double, 3, 4>& affine)
	{
		return
			{
				A00(affine), A01(affine), A02(affine), A03(affine),
				A10(affine), A11(affine), A12(affine), A13(affine),
				A20(affine), A21(affine), A22(affine), A23(affine),
				0, 0, 0, 1
			};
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
				viewer->GetOpenvrSystem()->GetControllerState(trackedEntity->mIndex, &controllerState, sizeof(controllerState));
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

		if (mMeshInstance)
		{
			// TODO: Is this correct?
			const mat<double, 3, 4> modelMatrix =
				del_row<3>(inverse(FromAffine(localMatrix)) * FromAffine(ToBoostQvm(componentState.mTrackingToComponentRenderModel)));

			mMeshInstance->SetPose(ToXrPose(modelMatrix));
		}
	}
}

#endif // #ifdef KROS_WITH_OPENVR
