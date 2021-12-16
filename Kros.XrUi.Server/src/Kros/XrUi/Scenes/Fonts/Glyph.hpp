#ifndef Kros_XrUi_Scenes_Fonts_Glyph_hpp
#define Kros_XrUi_Scenes_Fonts_Glyph_hpp

#include <boost/qvm/vec.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Kros::XrUi::Scenes::Fonts
{
	class Font;

	class Glyph
	{
		friend Font;

		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			Glyph(const Glyph& other) = default;
			Glyph(Glyph&& other) = default;

			boost::qvm::vec<Length, 2> GetSize() const;
			boost::qvm::vec<Length, 2> GetBearingForHorizontal() const;
			Length GetHorizontalAdvance() const;
		private:
			boost::qvm::vec<Length, 2> mSize;
			boost::qvm::vec<Length, 2> mHorizontalBearing;
			Length mHorizontalAdvance;

			Glyph(Font font, uint32_t index);
	};
}

#endif
