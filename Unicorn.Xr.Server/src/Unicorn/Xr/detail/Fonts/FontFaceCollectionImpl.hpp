#ifndef Unicorn_Xr_detail_Fonts_FontFaceCollectionImpl_hpp
#define Unicorn_Xr_detail_Fonts_FontFaceCollectionImpl_hpp

#include <harfbuzz/hb.h>

#include "FontFaceCollection.hpp"

namespace Unicorn::Xr::detail::Fonts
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
