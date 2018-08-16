#ifndef Unicorn_Xr_detail_Parts_Plane_hpp
#define Unicorn_Xr_detail_Parts_Plane_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Plane :
		public MovableEntity
	{
		public:
			explicit Plane(detail::Material material, bool isDoubleSided);
			explicit Plane(detail::Material material, boost::qvm::vec<Geometry::Length, 2> size, bool isDoubleSided);

			const boost::qvm::vec<Geometry::Length, 2> &GetSize() const;
			void SetSize(const boost::qvm::vec<Geometry::Length, 2> &size);
			void SetSize(Geometry::Length width, Geometry::Length height);

			bool GetIsDoubleSided() const;
			void SetIsDoubleSided(bool isDoubleSided);

			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<Geometry::Length, 2> mSize;
			bool mIsDoubleSided;

			detail::Material mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const boost::qvm::vec<Geometry::Length, 2> &Plane::GetSize() const
	{
		return mSize;
	}

	inline void Plane::SetSize(Geometry::Length width, Geometry::Length height)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 2>{ width, height });
	}

	inline bool Plane::GetIsDoubleSided() const
	{
		return mIsDoubleSided;
	}
}

#endif
