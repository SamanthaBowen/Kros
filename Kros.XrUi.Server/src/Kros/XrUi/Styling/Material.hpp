#ifndef Kros_XrUi_Styling_Material_hpp
#define Kros_XrUi_Styling_Material_hpp

#include <memory>
#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

namespace Ogre
{
	class Material;
}

namespace Kros::XrUi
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

namespace Kros::XrUi::Styling
{
	//! \brief Base class of all materials used for rendering.
	class Material :
		public Utils::equatable<Material>,
		public Utils::cloneable<Material>
	{
		friend XrUi::XrUiSession;
		friend XrUi::detail::Parts::Cube;
		friend XrUi::detail::Parts::InsideOutCube;
		friend XrUi::detail::Parts::IsoscelesTriangularPrism;
		friend XrUi::detail::Parts::Plane;
		friend XrUi::detail::Parts::WireCube;
		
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
	struct hash<Kros::XrUi::Styling::Material>
	{
		std::size_t operator()(const Kros::XrUi::Styling::Material &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
