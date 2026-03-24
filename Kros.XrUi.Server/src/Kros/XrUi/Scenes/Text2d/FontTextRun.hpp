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

#ifndef Kros_XrUi_Scenes_Text2d_FontTextRun_hpp
#define Kros_XrUi_Scenes_Text2d_FontTextRun_hpp

#include <boost/qvm/vec.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include <Kros/Utils/Text/utf_view.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Scenes/Fonts/Font.hpp"
#include "Kros/XrUi/Scenes/Fonts/FontRasterization.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshInstance.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshHandle.hpp"
#include "Kros/XrUi/Scenes/Materials/MaterialHandle.hpp"

#include <Kros/Utils/Geometry/BoxEdges2d.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

namespace Kros::XrUi::Scenes::Text2d
{
	class FontTextRun :
		public MovableEntity
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			FontTextRun(Fonts::Font font, Aux::Graphics::Colors::Colora color = Aux::Graphics::Colors::Color(1, 1, 1));
			~FontTextRun();

			void SetText
			(
				Utils::Text::utf8_view body,
				Utils::Text::utf8_view::text_iterator begin,
				Utils::Text::utf8_view::text_iterator end
			);

			boost::qvm::vec<Length, 2> GetScale() const;
			void SetScale(boost::qvm::vec<Length, 2> scale);

			size_t GetCaretRunCharCount() const;
			boost::qvm::vec<double, 2> GetCaretPosition(size_t runCharIndex) const;
			size_t GetCaretRunCharIndex(boost::qvm::vec<double, 2> position) const;
			Utils::BoxEdges2d<double> GetThickness() const;
			double GetBaselineLength();
		private:
			Fonts::FontRasterization mFontRasterization;
			Aux::Graphics::Colors::Colora mColor;
			boost::qvm::vec<Length, 2> mScale;
			std::vector<double> mCaretPositions;
			Utils::BoxEdges2d<double> mThickness;

			std::map<size_t, MaterialHandle> mMaterialsByGlyphRangeIndex;

			DynamicMeshHandle mMesh;
			std::unique_ptr<MeshInstance> mMeshInstance;
	};
}

#endif
