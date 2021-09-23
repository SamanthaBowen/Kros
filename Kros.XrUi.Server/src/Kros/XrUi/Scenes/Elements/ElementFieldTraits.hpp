#ifndef Kros_XrUi_Scenes_Elements_ElementFieldTraits_hpp
#define Kros_XrUi_Scenes_Elements_ElementFieldTraits_hpp

#include "ScalarFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct ElementFieldTraits;

	template <>
	struct ElementFieldTraits<float>
	{
		static inline constexpr const ScalarFormat Format = ScalarFormat::Float32;
	};
}

#endif
