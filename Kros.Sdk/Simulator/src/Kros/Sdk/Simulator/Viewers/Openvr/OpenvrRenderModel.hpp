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

#ifndef Kros_Sdk_Simulator_Viewers_Openvr_OpenvrRenderModel_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_OpenvrRenderModel_hpp

#ifdef KROS_WITH_OPENVR

#include <optional>

#include <Kros/XrUi/Entity.hpp>
#include <Kros/XrUi/Scenes/Meshes/MeshInstance.hpp>

namespace Kros::Sdk::Simulator::Viewers::Openvr
{
	class OpenvrTrackedEntity;
	class OpenvrController;

	class OpenvrRenderModel :
		public XrUi::Entity
	{
		friend class Openvr::OpenvrTrackedEntity;
		friend class Openvr::OpenvrController;

		public:
			bool GetIsAutoVisibility() const;
			void SetIsAutoVisibility(bool isAutoVisibility);

		private:
			bool mIsAutoVisibility;

			OpenvrTrackedEntity *mTrackedEntity;

			std::string mRenderModelName;
			std::optional<std::string> mComponentName;
			std::string mComponentRenderModelName;
			int32_t mTextureId;

			std::unique_ptr<XrUi::Scenes::MeshInstance> mMeshInstance;

			OpenvrRenderModel(OpenvrTrackedEntity *trackedEntity, const std::string &renderModelName, const std::optional<std::string> &componentName);

			void InitializeMesh();

			int32_t GetTextureId();
			void SetTextureId(int32_t textureId);

			void Update();
	};
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
