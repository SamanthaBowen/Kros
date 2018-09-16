#include "OpenvrTrackedEntity.hpp"

#include <openvr.h>

#include "../OpenvrSimulatorViewer.hpp"
#include "OpenvrRenderModel.hpp"

#include "Unicorn/Sdk/Simulator/Cursor.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Viewers;
using namespace Unicorn::Sdk::Simulator::Viewers::Openvr;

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

OpenvrTrackedEntity::OpenvrTrackedEntity(const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Tracked Entity", viewer, index)
{
}

OpenvrTrackedEntity::OpenvrTrackedEntity(const utf8 &name, const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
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
	return GetFloatProperty(mViewer.lock()->mOpenvrSystem, mIndex, vr::ETrackedDeviceProperty::Prop_DeviceBatteryPercentage_Float);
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
			yield_shared
			(
				new OpenvrRenderModel
				(
					static_pointer_cast<OpenvrTrackedEntity>(shared_from_this()),
					GetRenderModelName(), componentName
				)
			)
		);

	mRenderModels.emplace(componentName, renderModel);
	return renderModel;
}

string OpenvrTrackedEntity::GetRenderModelName()
{
	return GetStringProperty(mViewer.lock()->mOpenvrSystem, mIndex, vr::ETrackedDeviceProperty::Prop_RenderModelName_String);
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
