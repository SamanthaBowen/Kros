#ifndef Unicorn_Xr_detail_Parts_WireCube_hpp
#define Unicorn_Xr_detail_Parts_WireCube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

namespace Unicorn
{
namespace Xr
{
namespace detail
{
namespace Parts
{
	class WireCube :
		public MovableEntity
	{
		public:
			explicit WireCube(detail::Material material);
			explicit WireCube(detail::Material material, const boost::qvm::vec<double, 3> &size);

			const boost::qvm::vec<double, 3> &GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);
			void SetSize(double width, double height, double depth);
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<double, 3> mSize;
			detail::Material mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const boost::qvm::vec<double, 3> &WireCube::GetSize() const
	{
		return mSize;
	}

	inline void WireCube::SetSize(double width, double height, double depth)
	{
		SetSize(boost::qvm::vec<double, 3>{width, height, depth});
	}
}
}
}
}

#endif
