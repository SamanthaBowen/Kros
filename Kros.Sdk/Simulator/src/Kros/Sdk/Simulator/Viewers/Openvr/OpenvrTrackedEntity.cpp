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

#include "OpenvrTrackedEntity.hpp"

#include <openvr.h>

#include "../OpenvrViewer.hpp"
#include "OpenvrRenderModel.hpp"

#include "Kros/Sdk/Simulator/Cursor.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Viewers;
using namespace Kros::Sdk::Simulator::Viewers::Openvr;

namespace
{
	float GetFloatProperty(vr::IVRSystem *openvrSystem, uint32_t index, vr::ETrackedDeviceProperty property)
	{
		vr::ETrackedPropertyError error;

		return openvrSystem->GetFloatTrackedDeviceProperty(index, property, &error);
	}

	string GetStringProperty(vr::IVRSystem *openvrSystem, uint32_t index, vr::ETrackedDeviceProperty property)
	{
		vr::ETrackedPropertyError error;

		auto length = openvrSystem->GetStringTrackedDeviceProperty(index, property, nullptr, 0, &error);

		unique_ptr<char[]> buffer(new char[length]());
		openvrSystem->GetStringTrackedDeviceProperty(index, property, buffer.get(), length, &error);
		return string(buffer.get(), length - 1);
	}
}

OpenvrTrackedEntity::OpenvrTrackedEntity(OpenvrViewer *viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Tracked Entity", viewer, index)
{
}

OpenvrTrackedEntity::OpenvrTrackedEntity(const utf8 &name, OpenvrViewer *viewer, uint32_t index) :
	Entity(name),
	mViewer(viewer),
	mIndex(index)
{
	auto openvrRenderModels = vr::VRRenderModels();
	auto renderModelName = GetRenderModelName();
	auto componentNames = GetComponentNames();

	if (componentNames.empty())
		AddRenderModel();
	else
	{
		for (auto componentName : componentNames)
		{
			if (openvrRenderModels->GetComponentRenderModelName(renderModelName.c_str(), componentName.c_str(), nullptr, 0))
				AddRenderModel(componentName);
		}
	}
}

float OpenvrTrackedEntity::GetBatteryRatio()
{
	// TODO: What if device does not provide battery?
	return GetFloatProperty(mViewer->GetOpenvrSystem(), mIndex, vr::ETrackedDeviceProperty::Prop_DeviceBatteryPercentage_Float);
}

void OpenvrTrackedEntity::Update()
{
	for (const auto &renderModel : mRenderModels)
		renderModel.second->Update();
}

shared_ptr<OpenvrRenderModel> OpenvrTrackedEntity::AddRenderModel(const optional<string> &componentName)
{
	auto renderModel =
		AddChild
		(
			shared_ptr<OpenvrRenderModel>
			(
				new OpenvrRenderModel
				(
					this,
					GetRenderModelName(), componentName
				)
			)
		);

	mRenderModels.emplace(componentName, renderModel);
	return renderModel;
}

string OpenvrTrackedEntity::GetRenderModelName()
{
	return GetStringProperty(mViewer->GetOpenvrSystem(), mIndex, vr::ETrackedDeviceProperty::Prop_RenderModelName_String);
}

vector<string> OpenvrTrackedEntity::GetComponentNames()
{
	auto openvrRenderModels = vr::VRRenderModels();

	auto renderModel = GetRenderModelName();
	auto componentCount = openvrRenderModels->GetComponentCount(renderModel.c_str());

	vector<string> componentNames;
	componentNames.reserve(componentCount);

	for (decltype(componentCount) i = 0; i < componentCount; ++i)
	{
		auto length = openvrRenderModels->GetComponentName(renderModel.c_str(), i, nullptr, 0);
		unique_ptr<char[]> buffer(new char[length]());
		openvrRenderModels->GetComponentName(renderModel.c_str(), i, buffer.get(), length);

		componentNames.emplace_back(buffer.get(), length - 1);
	}

	return componentNames;
}

#endif // #ifdef KROS_WITH_OPENVR
