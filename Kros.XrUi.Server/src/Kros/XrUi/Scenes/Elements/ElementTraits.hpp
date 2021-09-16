#ifndef Kros_XrUi_Scenes_Elements_ElementTraits_hpp
#define Kros_XrUi_Scenes_Elements_ElementTraits_hpp

#include "ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct ElementFieldsTraits;

	template <typename T>
	struct ElementTraits
	{
		inline static ElementFormat Format =
			ElementFormat
			{
				sizeof(T),
				ElementFieldsTraits<T>::Fields
			};
	};
}

#include "Pixel.hpp"

#endif
