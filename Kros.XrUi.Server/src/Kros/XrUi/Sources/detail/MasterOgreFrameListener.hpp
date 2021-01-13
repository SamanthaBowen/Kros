#ifndef Unicorn_Xr_Widgets_Sources_detail_MasterOgreFrameListener_hpp
#define Unicorn_Xr_Widgets_Sources_detail_MasterOgreFrameListener_hpp

#include <memory>
#include <unordered_set>

#include <OgreFrameListener.h>
#include <OgreRoot.h>

namespace Unicorn::Xr::Sources
{
	template <typename T>
	class FramePolledPropertySource;

	namespace detail
	{
		class MasterOgreFrameListener :
			private Ogre::FrameListener
		{
			template <typename T>
			friend class Sources::FramePolledPropertySource;

			private:
				static MasterOgreFrameListener Instance;

				bool mListening;
				std::unordered_set<Ogre::FrameListener *> mListeners;
				std::unordered_set<Ogre::FrameListener *> mAddedListeners;
				std::unordered_set<Ogre::FrameListener *> mRemovedListeners;
				/*
					TODO: Mutex lock. Something like a mutex but with no cost
					as long as no listeners are being added or removed?
				*/

				MasterOgreFrameListener();

				void UpdateListeners();
				void AddListener(Ogre::FrameListener *listener);
				void RemoveListener(Ogre::FrameListener *listener);

				virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
				virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;
				virtual bool frameEnded(const Ogre::FrameEvent& evt) override;
		};
	}
}

#endif
