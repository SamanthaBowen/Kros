#ifndef Kros_XrUi_Scenes_Fonts_FontFaceCollection_hpp
#define Kros_XrUi_Scenes_Fonts_FontFaceCollection_hpp

#include <filesystem>
#include <optional>
#include <Kros/Aux/Fonts/FontFaceDescription.hpp>
#include "FontFace.hpp"

namespace Kros::XrUi::Scenes::Fonts
{
	class FontFace;

	namespace detail
	{
		struct FontFaceCollectionImpl;
	}

	class FontFaceCollection
	{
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
			std::shared_ptr<detail::FontFaceCollectionImpl> mImpl;
	};
}

#endif
