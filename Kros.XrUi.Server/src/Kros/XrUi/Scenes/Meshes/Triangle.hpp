#ifndef Kros_XrUi_Scenes_Meshes_Triangle_hpp
#define Kros_XrUi_Scenes_Meshes_Triangle_hpp

#include <array>

namespace Kros::XrUi::Scenes
{
	template <typename P>
	struct Triangle
	{
		using Point = P;

		std::array<P, 3> Points;
	};
}

#endif
