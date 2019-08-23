#ifndef Unicorn_Xr_detail_Fonts_FontFaceCollection_hpp
#define Unicorn_Xr_detail_Fonts_FontFaceCollection_hpp

#include <filesystem>
#include <memory>
#include <optional>
#include <vector>

#include <Unicorn/Aux/Fonts/FontFaceDescription.hpp>

namespace Unicorn::Xr::detail::Fonts
{
	class FontFace;

	class FontFaceCollection
	{
		friend FontFace;

		public:
			FontFaceCollection(const FontFaceCollection &other) = default;
			FontFaceCollection(FontFaceCollection &&other) = default;

			FontFaceCollection(std::vector<uint8_t> data);
			FontFaceCollection(const std::filesystem::path &filePath);

			~FontFaceCollection();

			size_t GetFacesCount() const;
			FontFace GetFace(size_t index) const;
			std::optional<FontFace> TryGetFace(const Aux::Fonts::FontFaceDescription &description) const;
		private:
			struct Impl;

			std::shared_ptr<const Impl> mImpl;
	};
}

#include "FontFace.hpp"

#endif
