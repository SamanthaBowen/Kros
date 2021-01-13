#include "Activity.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Reference;

Activity::Activity() :
	Activity("Untitled Activity", Grey, ActivityIntent({ "Blank" }))
{
}

Activity::Activity(utf8 title, Color accentColor, ActivityIntent intent) :
	mWindow(nullptr),
	mTitle(move(title)),
	mColor(accentColor),
	mIntent(move(intent)),
	mWidget(nullptr),
	mWidgetShared(nullptr)
{
}

Activity::Activity(utf8 title, Color accentColor, ActivityIntent intent, unique_ptr<Widget> widget) :
	mWindow(nullptr),
	mTitle(move(title)),
	mColor(accentColor),
	mIntent(move(intent)),
	mWidget(widget.get()),
	mWidgetShared(widget.release())
{
}

ActivityWindow *Activity::GetWindow()
{
	return mWindow;
}

void Activity::SetWindow(ActivityWindow *window)
{
	const auto oldWindow = exchange(mWindow, window);
	HandleWindowChanged(oldWindow, mWindow);
	mWindowChanged(oldWindow, mWindow);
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
	return mWidget;
}

void Activity::SetWidget(Widget *widget)
{
	if (mWidget != widget)
	{
		mWidgetShared = nullptr;

		const auto oldWidget = exchange(mWidget, widget);

		mWidgetChanged(oldWidget, mWidget);
	}
}

void Activity::SetWidget(shared_ptr<Widget> widget)
{
	if (mWidget != widget.get())
	{
		const auto oldWidgetKeepAlive = exchange(mWidgetShared, move(widget));
		const auto oldWidget = exchange(mWidget, mWidgetShared.get());

		mWidgetChanged(oldWidget, mWidget);
	}
}

void Activity::SetWidget(unique_ptr<Widget> widget)
{
	SetWidget(shared_ptr<Widget>(widget.release()));
}

void Activity::AddActionSet(ActionSet actionSet)
{
	if (mActionSets.insert(actionSet).second)
		mActionSetAdded(actionSet);
}
