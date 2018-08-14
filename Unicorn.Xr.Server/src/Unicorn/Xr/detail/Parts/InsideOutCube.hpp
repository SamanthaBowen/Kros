#ifndef Unicorn_Xr_detail_Parts_InsideOutCube_hpp
#define Unicorn_Xr_detail_Parts_InsideOutCube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class InsideOutCube :
		public MovableEntity
	{
		public:
			InsideOutCube();
			explicit InsideOutCube(Material material);
			explicit InsideOutCube(Material material, const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			// TODO: ? void SetSize(double width, double height, double depth);
			detail::Material GetMaterial() const;
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			Geometry::Size mSize;
			Material mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const Geometry::Size &InsideOutCube::GetSize() const
	{
		return mSize;
	}

	/* TODO: ?
	inline void InsideOutCube::SetSize(double width, double height, double depth)
	{
		SetSize(boost::qvm::vec<double, 3>{width, height, depth});
	}
	*/

	inline detail::Material InsideOutCube::GetMaterial() const
	{
		return mMaterial;
	}
}

#endif
