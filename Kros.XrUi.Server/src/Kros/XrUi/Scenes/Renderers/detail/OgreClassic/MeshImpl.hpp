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

#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_MeshImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_MeshImpl_hpp

#include <OgreMesh.h>

#include "Kros/XrUi/Scenes/Meshes/MeshHandle.hpp"

#include "Bounds.hpp"

namespace Kros::XrUi::Scenes
{
	class OgreClassicRenderer;
}

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct MeshImpl final :
		public Scenes::MeshImpl
	{
		OgreClassicRenderer *const Renderer;
		const std::shared_ptr<Ogre::Mesh> Mesh;
		Bounds Bounds;

		MeshImpl(OgreClassicRenderer* renderer, std::shared_ptr<Ogre::Mesh> mesh);

		virtual bool GetIsDynamic() override final;
		virtual void Set(struct Mesh value) override final;

		void AddSubmesh(Submesh submesh);
	};
}

#endif
