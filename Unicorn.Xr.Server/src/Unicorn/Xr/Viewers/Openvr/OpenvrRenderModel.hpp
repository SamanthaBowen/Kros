#ifndef Unicorn_Xr_Viewers_Openvr_OpenvrRenderModel_hpp
#define Unicorn_Xr_Viewers_Openvr_OpenvrRenderModel_hpp

#include <optional>
#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Viewers
{
namespace Openvr
{
	class OpenvrTrackedEntity;
	class OpenvrController;

	class OpenvrRenderModel :
		public Entity
	{
		friend class Openvr::OpenvrTrackedEntity;
		friend class Openvr::OpenvrController;

		public:
			bool GetIsAutoVisibility() const;
			void SetIsAutoVisibility(bool isAutoVisibility);

		private:
			bool mIsAutoVisibility;

			std::weak_ptr<OpenvrTrackedEntity> mTrackedEntity;

			std::string mRenderModelName;
			std::optional<std::string> mComponentName;
			std::string mComponentRenderModelName;
			int32_t mTextureId;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;

			OpenvrRenderModel(std::shared_ptr<OpenvrTrackedEntity> trackedEntity, const std::string &renderModelName, const std::optional<std::string> &componentName);

			void InitializeOgre();
			Utils::locked_ptr<Ogre::SceneNode> GetOgreInnerSceneNode();

			int32_t GetTextureId();
			void SetTextureId(int32_t textureId);

			void Update();
	};
}
}
}
}

#endif
