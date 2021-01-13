#include "ColoraSpec.hpp"

#include "Groups/ColorStyle.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;

Colora ColoraSpecReferenceComputation::Compute
(
	optional<reference_wrapper<const ColorStyle>> colorStyle,
	optional<reference_wrapper<const Colora>> parent
) const
{
	Colora colora;

	switch (mReference)
	{
		case Inherit:
			colora = parent.value();
			break;
		case Foreground:
			if (colorStyle)
				colora = colorStyle.value().get().Color;
			else
				throw logic_error("Foreground Color can not be referenced before ColorStyle is fully defined.");
			break;
		case Background:
			if (colorStyle)
				colora = colorStyle.value().get().BackgroundColor;
			else
				throw logic_error("Background Color can not be referenced before ColorStyle is fully defined.");
			break;
		case Accent:
			if (colorStyle)
				colora = colorStyle.value().get().AccentColor;
			else
				throw logic_error("Accent Color can not be referenced before ColorStyle is fully defined.");
			break;
		case Text:
			if (colorStyle)
				colora = colorStyle.value().get().TextColor;
			else
				throw logic_error("Text Color can not be referenced before ColorStyle is fully defined.");
			break;
	}

	colora.Red *= mColorMultiplier;
	colora.Green *= mColorMultiplier;
	colora.Blue *= mColorMultiplier;
	colora.Alpha *= mAlphaMultiplier;

	return colora.Blend(mBlendOver);
}
