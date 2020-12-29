#ifndef Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrTrackedEntity_hpp
#define Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrTrackedEntity_hpp

#ifdef UNICORN_WITH_OPENVR

#include <optional>

#include <Unicorn/Xr/Entity.hpp>

namespace Unicorn::Sdk::Simulator::Viewers
{
	class OpenvrViewer;

	namespace Openvr
	{
		class OpenvrRenderModel;

		class OpenvrTrackedEntity :
			public Xr::Entity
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

#endif // #ifdef UNICORN_WITH_OPENVR

#endif
