#ifndef Unicorn_Xr_Parts_InsideCube_hpp
#define Unicorn_Xr_Parts_InsideCube_hpp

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
	class InsideOutCube :
		public MovableEntity
	{
		public:
			enum class Material
			{
				Paper
			};

			InsideOutCube();
			explicit InsideOutCube(boost::qvm::vec<double, 3> size);

			boost::qvm::vec<double, 3> GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);

			Material GetMaterial() const;
			void SetMaterial(Material material);
		protected:
			virtual void HandleSceneChanged() override;
		private:
			boost::qvm::vec<double, 3> mSize;
			Material mMaterial;

			Ogre::Entity *mOgreEntity;
	};
}
}
}

#endif
