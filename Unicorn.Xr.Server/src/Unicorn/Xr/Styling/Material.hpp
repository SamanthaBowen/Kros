#ifndef Unicorn_Xr_Styling_Material_hpp
#define Unicorn_Xr_Styling_Material_hpp

#include <memory>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

namespace Ogre
{
	class Material;
}

namespace Unicorn::Xr::Styling
{
	class Material
	{
		public:
			virtual ~Material() = default;
		private:
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() = 0;
	};
}

#endif
