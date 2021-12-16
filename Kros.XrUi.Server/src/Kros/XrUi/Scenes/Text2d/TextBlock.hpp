#ifndef Kros_XrUi_Scenes_Text2d_TextBlock_hpp
#define Kros_XrUi_Scenes_Text2d_TextBlock_hpp

#include <boost/qvm/vec.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Scenes/Fonts/Font.hpp"

namespace Kros::XrUi::Scenes::Text2d
{
	class TextBlock :
		public Entity
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			TextBlock(Fonts::Font initialFont);
			~TextBlock();

			boost::qvm::vec<Length, 2> GetSize() const;
			void SetSize(boost::qvm::vec<Length, 2> size);

			// TODO: Support overflow methods besides scaling.

			// TODO: Allow vertical text layout.

			double GetLineSpacingRatio() const;
			void SetLineSpacingRatio(double lineSpacingRatio);

			// TODO: Support "Start" and "End" logical alignments that depend on writing direction of script.
			boost::qvm::vec<double, 2> GetLineAlignment() const;
			void SetLineAlignment(boost::qvm::vec<double, 2> lineAlignment);

			// TODO: TextStyle with Font and Color.
			void AddRun
			(
				Fonts::Font font, Aux::Graphics::Colors::Colora color,
				Utils::Text::utf8_view body,
				Utils::Text::utf8_view::text_iterator begin,
				Utils::Text::utf8_view::text_iterator end
			);

			void AddRun
			(
				Fonts::Font font, Aux::Graphics::Colors::Colora color,
				Utils::Text::utf8_view body
			);

			void AddLineBreak(Fonts::Font initialFont);

			boost::qvm::vec<Length, 2> GetCaretPosition(size_t line, size_t lineChar) const;
			//std::pait<size_t, size_t> GetCaretLineAndLineChar(boost::qvm::vec<Length, 2> position) const;
		private:
			class Line;

			boost::qvm::vec<Length, 2> mSize;
			boost::qvm::vec<double, 2> mSizePreferred;
			double mLineSpacingRatio;
			boost::qvm::vec<double, 2> mLineAlignment;
			std::vector<Line> mLines;
			Length mSecondaryScale;

			void UpdatePreferredLayout();
			void UpdateLayout();
	};

	inline void TextBlock::AddRun
	(
		Fonts::Font font, Aux::Graphics::Colors::Colora color,
		Utils::Text::utf8_view body
	)
	{
		AddRun(std::move(font), color, body, body.begin(), body.end());
	}
}

#endif
