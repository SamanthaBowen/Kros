#ifndef Unicorn_Xr_detail_Fonts_FontFaceCollection_hpp
#define Unicorn_Xr_detail_Fonts_FontFaceCollection_hpp

#include <memory>
#include <vector>
#include <harfbuzz/hb.h>

namespace Unicorn::Xr::detail::Fonts
{
	class FontFace;

	class FontFaceCollection
	{
		friend FontFace;

		public:
			FontFaceCollection(const FontFaceCollection &other) = default;
			FontFaceCollection(FontFaceCollection &&other) = default;

			~FontFaceCollection();

			size_t GetFacesCount();
		private:
			struct Impl
			{
				std::vector<uint8_t> Data;
				hb_blob_t *Harfbuzz;

				Impl(std::vector<uint8_t> data);
				~Impl();
			};

			std::shared_ptr<const Impl> mImpl;

			FontFaceCollection(std::vector<uint8_t> data);
	};
}

#endif
