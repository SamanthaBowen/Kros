#ifndef Kros_XrUi_Scenes_Meshes_Topologies_Line_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_Line_hpp

#include <array>

namespace Kros::XrUi::Scenes
{
	template <typename P>
	struct Line
	{
		using Point = P;

		std::array<P, 2> Points;

		constexpr Line<P> Inverted() const;
	};

	template <typename P>
	inline constexpr Line<P> Line<P>::Inverted() const
	{
		return { std::get<1>(Points), std::get<0>(Points) };
	}
}

#endif
