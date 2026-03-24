/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
