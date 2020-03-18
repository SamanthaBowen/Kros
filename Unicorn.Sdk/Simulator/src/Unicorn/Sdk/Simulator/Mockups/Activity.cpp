#include "Activity.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Sdk::Simulator::Mockups;

namespace
{
	constexpr Color FromRgb(Rgb<float> relative)
	{
		return
			{
				relative.R,
				relative.G,
				relative.B
			};
	}

	// TODO: Move stuff like this to <Unicorn/Xr/Reference/Colors.hpp>
	constexpr auto Grey = FromRgb(Rgb<uint8_t>(0x80, 0x80, 0x80));
}

Activity::Activity(unique_ptr<Widget> widget) :
	mTitle("Untitled Activity"),
	mColor(Grey),
	mIntent(ActivityIntent({ "Blank" })),
	mWidget(move(widget))
{
}

Activity::Activity(utf8 title, Color accentColor, ActivityIntent intent, unique_ptr<Widget> widget) :
	mTitle(move(title)),
	mColor(accentColor),
	mIntent(move(intent)),
	mWidget(move(widget))
{
}

utf8 Activity::GetTitle() const
{
	return mTitle;
}

void Activity::SetTitle(utf8 title)
{
	const auto oldTitle = exchange(mTitle, move(title));

	mTitleChanged(oldTitle, mTitle);
}

Color Activity::GetAccentColor() const
{
	return mColor;
}

void Activity::SetAccentColor(Color accentColor)
{
	const auto oldColor = exchange(mColor, accentColor);

	mColorChanged(oldColor, mColor);
}

ActivityIntent Activity::GetIntent() const
{
	return mIntent;
}

void Activity::SetIntent(ActivityIntent intent)
{
	const auto oldIntent = exchange(mIntent, move(intent));

	mIntentChanged(oldIntent, mIntent);
}

Widget *Activity::GetWidget() const
{
	return mWidget.get();
}
