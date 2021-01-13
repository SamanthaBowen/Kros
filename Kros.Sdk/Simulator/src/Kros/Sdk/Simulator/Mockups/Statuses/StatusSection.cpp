#include "StatusSection.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;

StatusSection::StatusSection(utf8 name, const Color &color) :
	Section(move(name))
{
	SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Accent },
			StyleBlock
			{
				ColorStyleSpec
				{
					ColoraSpec::Unspecified,	// Foreground
					//ColoraSpec::Unspecified,	// Background
					color,						// Background	// HACK: For some reason, it won't correctly use accent color, probably because it's using the parent's accent color.
					color						// Accent
				}
			}
		}
	);
}
