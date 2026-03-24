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

#ifndef Kros_Sdk_Simulator_Viewers_Openvr_OpenvrTrackedEntity_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_OpenvrTrackedEntity_hpp

#ifdef KROS_WITH_OPENVR

#include <optional>

#include <Kros/XrUi/Entity.hpp>

namespace Kros::Sdk::Simulator::Viewers
{
	class OpenvrViewer;

	namespace Openvr
	{
		class OpenvrRenderModel;

		class OpenvrTrackedEntity :
			public XrUi::Entity
		{
			friend class Viewers::OpenvrViewer;
			friend class Openvr::OpenvrRenderModel;

			public:
				float GetBatteryRatio();

				const std::unordered_map<std::optional<std::string>, std::shared_ptr<OpenvrRenderModel>> &GetRenderModels();
			protected:
				OpenvrViewer *mViewer;
				uint32_t mIndex;

				OpenvrTrackedEntity(OpenvrViewer *viewer, uint32_t index);
				OpenvrTrackedEntity(const Utils::Text::utf8 &name, OpenvrViewer *viewer, uint32_t index);

				virtual void Update();

				std::string GetRenderModelName();
				std::vector<std::string> GetComponentNames();

				std::shared_ptr<OpenvrRenderModel> AddRenderModel(const std::optional<std::string> &componentName = std::nullopt);
			private:
				std::unordered_map<std::optional<std::string>, std::shared_ptr<OpenvrRenderModel>> mRenderModels;
		};

		inline const std::unordered_map<std::optional<std::string>, std::shared_ptr<OpenvrRenderModel>> &OpenvrTrackedEntity::GetRenderModels()
		{
			return mRenderModels;
		}
	}
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
