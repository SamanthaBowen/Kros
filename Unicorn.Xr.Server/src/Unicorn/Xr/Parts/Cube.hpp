#ifndef Unicorn_Xr_Parts_Cube_hpp
#define Unicorn_Xr_Parts_Cube_hpp

#include <boost/qvm/vec.hpp>
#include "Unicorn/Xr/Entity.hpp"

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
	class Cube :
		public Entity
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
