#ifndef Unicorn_Xr_detail_Parts_IsoscelesTriangularPrism_hpp
#define Unicorn_Xr_detail_Parts_IsoscelesTriangularPrism_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class IsoscelesTriangularPrism :
		public MovableEntity
	{
		public:
			IsoscelesTriangularPrism();
			explicit IsoscelesTriangularPrism(Material material);
			explicit IsoscelesTriangularPrism(Material material, const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetHeight(Geometry::Length height);
			void SetWidth(Geometry::Length width);
			void SetThickness(Geometry::Length thickness);
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			Geometry::Size mSize;
			Material mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const Geometry::Size &IsoscelesTriangularPrism::GetSize() const
	{
		return mSize;
	}
}

#endif
