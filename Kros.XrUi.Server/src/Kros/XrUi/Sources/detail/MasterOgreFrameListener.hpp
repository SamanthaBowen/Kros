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

#ifndef Kros_XrUi_Widgets_Sources_detail_MasterOgreFrameListener_hpp
#define Kros_XrUi_Widgets_Sources_detail_MasterOgreFrameListener_hpp

#include <memory>
#include <unordered_set>

#include <OgreFrameListener.h>
#include <OgreRoot.h>

namespace Kros::XrUi::Sources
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
