#ifndef Unicorn_Xr_detail_Parts_Cube_hpp
#define Unicorn_Xr_detail_Parts_Cube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube :
		public MovableEntity
	{
		public:
			Cube();
			explicit Cube(Material material);
			explicit Cube(Material material, const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			// TODO: void SetSize(double width, double height, double depth);
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			Geometry::Size mSize;
			Material mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const Geometry::Size &Cube::GetSize() const
	{
		return mSize;
	}

	/* TODO: ?
	inline void Cube::SetSize(double width, double height, double depth)
	{
		SetSize(boost::qvm::vec<double, 3>{width, height, depth});
	}
	*/
}

#endif
