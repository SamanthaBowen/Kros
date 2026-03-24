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
