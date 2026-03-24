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

#ifndef Kros_XrUi_Scenes_Text2d_GlyphMap_hpp
#define Kros_XrUi_Scenes_Text2d_GlyphMap_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Geometry/BoxEdges2d.hpp>
#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/XrUi/Scenes/TextureUnitView.hpp"
#include "Kros/XrUi/Scenes/Images/ImageHandle.hpp"
#include "Kros/XrUi/Scenes/Fonts/FontRasterization.hpp"

namespace Kros::XrUi::Scenes::Text2d
{
	class GlyphMap
	{
		public:
			struct key
			{
				Fonts::FontRasterization FontRasterization;
				std::pair<uint32_t, uint32_t> GlyphRange;

				key(Fonts::FontRasterization fontRasterization, std::pair<uint32_t, uint32_t> glyphRange);

				bool operator ==(const key& rhs) const;
				bool operator !=(const key& rhs) const;
			};

			GlyphMap(struct key key);
			GlyphMap(Fonts::FontRasterization fontRasterization, std::pair<uint32_t, uint32_t> glyphRange);

			const key& get_key() const;

			ImageHandle GetImage() const;
			std::shared_ptr<TextureUnitView> GetTextureUnitView() const;
			Utils::BoxEdges2d<double> GetGlyph(uint32_t index) const;
		private:
			key mKey;
			ImageHandle mImage;
			boost::qvm::vec<size_t, 2> mImageSize;
			std::shared_ptr<TextureUnitView> mTextureUnitView;
	};

	inline size_t hash_value(const GlyphMap::key& obj)
	{
		return Utils::combined_hash(obj.FontRasterization, obj.GlyphRange);
	}

	inline GlyphMap::key::key(Fonts::FontRasterization fontRasterization, std::pair<uint32_t, uint32_t> glyphRange) :
		FontRasterization(std::move(fontRasterization)),
		GlyphRange(glyphRange)
	{
	}

	inline bool GlyphMap::key::operator ==(const key& rhs) const
	{
		return
			(FontRasterization == rhs.FontRasterization) and
			(GlyphRange == rhs.GlyphRange);
	}

	inline bool GlyphMap::key::operator !=(const key& rhs) const
	{
		return !(*this == rhs);
	}

	inline GlyphMap::GlyphMap(struct key key) :
		GlyphMap(std::move(key.FontRasterization), key.GlyphRange)
	{
	}

	inline const GlyphMap::key& GlyphMap::get_key() const
	{
		return mKey;
	}
}

#endif
