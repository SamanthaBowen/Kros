#ifndef Unicorn_Xr_detail_Parts_InsideOutCube_hpp
#define Unicorn_Xr_detail_Parts_InsideOutCube_hpp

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
	class InsideOutCube :
		public MovableEntity
	{
		public:
			InsideOutCube();
			explicit InsideOutCube(Material material);
			explicit InsideOutCube(Material material, const boost::qvm::vec<double, 3> &size);

			const boost::qvm::vec<double, 3> &GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);
			void SetSize(double width, double height, double depth);
			detail::Material GetMaterial() const;
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<double, 3> mSize;
			Material mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const boost::qvm::vec<double, 3> &InsideOutCube::GetSize() const
	{
		return mSize;
	}

	inline void InsideOutCube::SetSize(double width, double height, double depth)
	{
		SetSize(boost::qvm::vec<double, 3>{width, height, depth});
	}

	inline detail::Material InsideOutCube::GetMaterial() const
	{
		return mMaterial;
	}
}
}
}
}

#endif
