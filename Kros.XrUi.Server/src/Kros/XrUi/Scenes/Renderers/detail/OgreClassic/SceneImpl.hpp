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

#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_SceneImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_SceneImpl_hpp

#include <OgreSceneManager.h>

#include "Kros/XrUi/Scenes/Nodes/TreeNode.hpp"

#include "NodeImpl.hpp"

namespace Kros::XrUi::Scenes
{
	class Scene;
}

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	class SceneImpl :
		public OgreClassic::NodeImpl
	{
		public:
			SceneImpl(OgreClassicRenderer* renderer, Scene* scene);
		private:
			Scene* mScene;
			std::unique_ptr<Ogre::SceneManager> mSceneManager;

			virtual void GenerateOgre() override final;
	};
}

#endif
