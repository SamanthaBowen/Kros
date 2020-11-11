#ifndef Unicorn_Xr_Styling_Material_hpp
#define Unicorn_Xr_Styling_Material_hpp

#include <memory>
#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/equatable.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

namespace Ogre
{
	class Material;
}

namespace Unicorn::Xr
{
	class XrUiSession;
	
	namespace detail::Parts
	{
		class Cube;
		class InsideOutCube;
		class IsoscelesTriangularPrism;
		class Plane;
		class WireCube;
	}
}

namespace Unicorn::Xr::Styling
{
	//! \brief Base class of all materials used for rendering.
	class Material :
		public Utils::equatable<Material>,
		public Utils::cloneable<Material>
	{
		friend Xr::XrUiSession;
		friend Xr::detail::Parts::Cube;
		friend Xr::detail::Parts::InsideOutCube;
		friend Xr::detail::Parts::IsoscelesTriangularPrism;
		friend Xr::detail::Parts::Plane;
		friend Xr::detail::Parts::WireCube;
		
		public:
			virtual ~Material() = default;
		protected:
			constexpr Material() = default;
		// TODO: Make GetOgreMaterial private?
		//private:
		public:
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const = 0;
	};
}

namespace std
{
	template<>
	struct hash<Unicorn::Xr::Styling::Material>
	{
		std::size_t operator()(const Unicorn::Xr::Styling::Material &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
