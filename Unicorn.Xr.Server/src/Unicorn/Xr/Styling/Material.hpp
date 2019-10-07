#ifndef Unicorn_Xr_Styling_Material_hpp
#define Unicorn_Xr_Styling_Material_hpp

#include <memory>
#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

namespace Ogre
{
	class Material;
}

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
	class InsideOutCube;
	class IsoscelesTriangularPrism;
	class Plane;
	class WireCube;
}

namespace Unicorn::Xr::Styling
{
	class Material :
		public Utils::cloneable<Material>
	{
		friend detail::Parts::Cube;
		friend detail::Parts::InsideOutCube;
		friend detail::Parts::IsoscelesTriangularPrism;
		friend detail::Parts::Plane;
		friend detail::Parts::WireCube;
		
		public:
			virtual ~Material() = default;
		private:
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const = 0;
	};
}

#endif
