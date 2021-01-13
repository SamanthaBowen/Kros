#ifndef Kros_XrUi_detail_Fonts_FontFaceCollectionImpl_hpp
#define Kros_XrUi_detail_Fonts_FontFaceCollectionImpl_hpp

#include <harfbuzz/hb.h>

#include "FontFaceCollection.hpp"

namespace Kros::XrUi::detail::Fonts
{
	struct FontFaceCollection::Impl
	{
		std::vector<uint8_t> Data;
		hb_blob_t *Harfbuzz;
		mutable std::vector<std::optional<FontFace>> FacesCache;

		Impl(std::vector<uint8_t> data);
		~Impl();
	};
}

#endif
