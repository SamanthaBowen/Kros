#ifndef Unicorn_Xr_detail_Parts_WireCube_hpp
#define Unicorn_Xr_detail_Parts_WireCube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class WireCube :
		public MovableEntity
	{
		public:
			explicit WireCube(detail::Material material);
			explicit WireCube(detail::Material material, const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			// TODO: ? void SetSize(double width, double height, double depth);
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			Geometry::Size mSize;
			detail::Material mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const Geometry::Size &WireCube::GetSize() const
	{
		return mSize;
	}

	/* TODO: ?
	inline void WireCube::SetSize(double width, double height, double depth)
	{
		SetSize(boost::qvm::vec<double, 3>{width, height, depth});
	}
	*/
}

#endif
