#ifndef Kros_XrUi_Scenes_Fonts_detail_FontFaceCollectionImpl_hpp
#define Kros_XrUi_Scenes_Fonts_detail_FontFaceCollectionImpl_hpp

#include <memory>
#include <vector>
#include <harfbuzz/hb.h>

namespace Kros::XrUi::Scenes::Fonts::detail
{
	struct FontFaceImpl;

	struct FontFaceCollectionImpl
	{
		std::vector<uint8_t> Data;
		hb_blob_t *Harfbuzz;
		std::vector<std::weak_ptr<FontFaceImpl>> FacesCached;

		FontFaceCollectionImpl(std::vector<uint8_t> data);
		~FontFaceCollectionImpl();
	};
}

#endif
