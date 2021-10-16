#ifndef Kros_XrUi_Scenes_Meshes_Topologies_Triangle_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_Triangle_hpp

#include <array>

namespace Kros::XrUi::Scenes
{
	template <typename P>
	struct Triangle
	{
		using Point = P;

		std::array<P, 3> Points;

		constexpr Triangle<P> Inverted() const;
	};

	template <typename P>
	inline constexpr Triangle<P> Triangle<P>::Inverted() const
	{
		return { std::get<2>(Points), std::get<1>(Points), std::get<0>(Points) };
	}
}

#endif
