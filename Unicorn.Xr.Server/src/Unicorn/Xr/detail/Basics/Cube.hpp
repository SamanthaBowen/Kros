#ifndef Unicorn_Xr_detail_Basics_Cube_hpp
#define Unicorn_Xr_detail_Basics_Cube_hpp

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
	// TODO: Use material IDs so no Theme Changed handling is required for users of detail::Basics/detail::Parts.
	class Cube :
		public MovableEntity
	{
		public:
			Cube();
			explicit Cube(const boost::qvm::vec<double, 3> &size);

			const boost::qvm::vec<double, 3> &GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);
			void SetSize(double width, double height, double depth);
			void SetMaterial(const std::shared_ptr<Ogre::Material> &material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<double, 3> mSize;
			std::shared_ptr<Ogre::Material> mMaterial;

			Ogre::SceneNode *mOgreInner;
			Ogre::Entity *mOgreEntity;
	};

	inline const boost::qvm::vec<double, 3> &Cube::GetSize() const
	{
		return mSize;
	}

	inline void Cube::SetSize(double width, double height, double depth)
	{
		SetSize(boost::qvm::vec<double, 3>{width, height, depth});
	}
}
}
}
}

#endif
