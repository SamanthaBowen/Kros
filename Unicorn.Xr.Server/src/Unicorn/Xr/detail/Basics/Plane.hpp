#ifndef Unicorn_Xr_detail_Basics_Plane_hpp
#define Unicorn_Xr_detail_Basics_Plane_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"

namespace Ogre
{
	class Material;
}

namespace Unicorn
{
namespace Xr
{
namespace detail
{
namespace Basics
{
	class Plane :
		public MovableEntity
	{
		public:
			explicit Plane(bool isDoubleSided);
			explicit Plane(boost::qvm::vec<double, 2> size, bool isDoubleSided);

			const boost::qvm::vec<double, 2> &GetSize() const;
			void SetSize(const boost::qvm::vec<double, 2> &size);
			void SetSize(double width, double height);

			bool GetIsDoubleSided() const;
			void SetIsDoubleSided(bool isDoubleSided);

			void SetMaterial(const std::shared_ptr<Ogre::Material> &material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<double, 2> mSize;
			bool mIsDoubleSided;

			std::shared_ptr<Ogre::Material> mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const boost::qvm::vec<double, 2> &Plane::GetSize() const
	{
		return mSize;
	}

	inline void Plane::SetSize(double width, double height)
	{
		SetSize(boost::qvm::vec<double, 2>{width, height});
	}

	inline bool Plane::GetIsDoubleSided() const
	{
		return mIsDoubleSided;
	}
}
}
}
}

#endif
