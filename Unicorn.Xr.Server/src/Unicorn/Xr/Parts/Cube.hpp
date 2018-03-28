#ifndef Unicorn_Xr_Parts_Cube_hpp
#define Unicorn_Xr_Parts_Cube_hpp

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
	// TODO: Replace with Xr::detail::Basics, then rename Xr::detail::Basics to Xr::detail::Parts.
	class Cube :
		public MovableEntity
	{
		public:
			Cube();
			explicit Cube(boost::qvm::vec<double, 3> size);

			const boost::qvm::vec<double, 3> &GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);

			bool GetHighlighted() const;
			void SetHighlighted(bool highlighted);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<double, 3> mSize;
			bool mHighlighted;

			Ogre::Entity *mOgreEntity;
	};
}
}
}

#endif
