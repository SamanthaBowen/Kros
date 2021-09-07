#ifndef Kros_Sdk_Simulator_Viewers_Openvr_OpenvrRenderModel_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_OpenvrRenderModel_hpp

#ifdef KROS_WITH_OPENVR

#include <optional>

#include <OgreEntity.h>
#include <Kros/XrUi/Entity.hpp>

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

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;

			OpenvrRenderModel(OpenvrTrackedEntity *trackedEntity, const std::string &renderModelName, const std::optional<std::string> &componentName);

			void InitializeOgre();
			Utils::locked_ptr<Ogre::SceneNode> GetOgreInnerSceneNode();

			int32_t GetTextureId();
			void SetTextureId(int32_t textureId);

			void Update();
	};
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
