#ifndef Unicorn_Xr_Parts_Plane_hpp
#define Unicorn_Xr_Parts_Plane_hpp

#include <boost/qvm/vec.hpp>
#include "Unicorn/Xr/MovableEntity.hpp"

namespace Ogre
{
	class Entity;
}

namespace Unicorn
{
namespace Xr
{
namespace Parts
{
	class Plane :
		public MovableEntity
	{
		public:
			explicit Plane(bool isDoubleSided);
			explicit Plane(boost::qvm::vec<double, 3> size, bool isDoubleSided);

			boost::qvm::vec<double, 3> GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);

			bool GetIsDoubleSided() const;
			void SetIsDoubleSided(bool isDoubleSided);

			bool GetHighlighted() const;
			void SetHighlighted(bool highlighted);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<double, 3> mSize;
			bool mIsDoubleSided;
			bool mHighlighted;

			Ogre::Entity *mOgreEntity;
	};
}
}
}

#endif
