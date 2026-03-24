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

#ifndef Kros_XrUi_Scenes_Meshes_MeshInstance_hpp
#define Kros_XrUi_Scenes_Meshes_MeshInstance_hpp

// TODO: Change from MovableEntity to Node.

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Geometry/Quantities.hpp"

#include "MeshHandle.hpp"

namespace Ogre
{
	class Entity;
	class SubEntity;
	class Material;
	class SceneNode;
}

namespace Kros::XrUi::Scenes
{
	class SubmeshInstance;

	class MeshInstance :
		public MovableEntity
	{
		public:
			MeshInstance(MeshHandle mesh);
			MeshInstance(MeshHandle mesh, MaterialHandle material);

			boost::qvm::vec<Geometry::Length, 3> GetScale() const;
			void SetScale(boost::qvm::vec<Geometry::Length, 3> scale);
			void SetScale(Geometry::Length x, Geometry::Length y, Geometry::Length z);
			void SetMaterial(MaterialHandle material);
			void ResetMaterials();

			const SubmeshInstance &GetSubmeshInstance(size_t index) const;
			SubmeshInstance &GetSubmeshInstance(size_t index);
		private:
			MeshHandle mMesh;
			boost::qvm::vec<Geometry::Length, 3> mScale;
			Ogre::Entity *mOgre;
			std::vector<SubmeshInstance> mSubs;

			boost::signals2::scoped_connection mIsPresentedEffectiveChangedConnection;

			void InitializeOgre();
			void UpdateScale();
			void HandleEffectiveIsPresentedChanged(bool newIsPresented);
	};

	class SubmeshInstance
	{
		friend MeshInstance;

		public:
			void SetMaterial(MaterialHandle material);
			void ResetMaterial();
		private:
			Ogre::SubEntity *mOgre;

			SubmeshInstance(Ogre::SubEntity *ogre);
	};

	inline void MeshInstance::SetScale(Geometry::Length x, Geometry::Length y, Geometry::Length z)
	{
		return SetScale({ x, y, z });
	}
}

#endif
