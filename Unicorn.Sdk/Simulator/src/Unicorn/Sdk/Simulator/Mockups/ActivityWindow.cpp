#define BOOST_BIND_NO_PLACEHOLDERS

#include "ActivityWindow.hpp"

#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include "Station.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Reference;

ActivityWindow::ActivityWindow(Station *station) :
	Window("Activity Window", Grey, nullptr),
	mStation(station),
	mIsHidden(false)
{
	mTitleContainer = make_unique<LinearContainer>("Title Container", DirectionSpec::NextLine);
	mTitleMainRow = make_unique<LinearContainer>("Title Main Row", DirectionSpec::Next);
	mTitleNavigationRow = make_unique<LinearContainer>("Title Navigation Row", DirectionSpec::Next);

	mIsHiddenButton =
		make_unique<ToggleButton>
		(
			"Is Hidden Button",
			make_shared<PropertySource<bool>>
			(
				bind(&ActivityWindow::GetIsHidden, this), bind(&ActivityWindow::SetIsHidden, this, _1),
				[this] (auto &&handler) { return AddIsHiddenChangedHandler(handler); }
			)
		);

	mIsHiddenButton->SetFaceWidget(make_unique<Label>("hbl", "-"));
	mCloseButton = make_unique<ProcedureButton>("Close Button", bind(&ActivityWindow::Close, this));
	mCloseButton->SetFaceWidget(make_unique<Label>("cbl", "X"));

	mBackButton = make_unique<ProcedureButton>("Back Button");
	mBackButton->SetFaceWidget(make_unique<Label>("bbl", "<"));
	mForwardButton = make_unique<ProcedureButton>("Forward Button");
	mForwardButton->SetFaceWidget(make_unique<Label>("fbl", ">"));

	mTitleLabel = make_unique<Label>("Window Title Label", "");
	mTitleLabel->SetSpecifiedStyle
	(
		StyleBlock
		{
			BoxingStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 1*cm, 1*cm }, { 0*cm, 0*cm }, { 0*cm, 0*cm } },	// Padding
			},
		}
	);

	mTitleMainRow->SetSpecifiedStyle
	(
		StyleBlock
		{
			BoxingStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 2*cm, 2*cm }, { 1*cm, 1*cm }, { 0*cm, 0*cm } },	// Padding
			},
			TextStyleSpec { 1.75*cm }
		}
	);

	mTitleMainRow->AddWidget(mTitleLabel.get(), LinearContainer::AlongSizeMode::Max);
	mTitleMainRow->AddWidget(mIsHiddenButton.get());
	mTitleMainRow->AddWidget(mCloseButton.get());

	mIntentBar = make_unique<ActivityIntentBar>();
	mIntentBar->SetValue(ActivityIntent({ "Mockups", "Scrollable Test" }));

	mIntentBarIntentRequestedConnection =
		mIntentBar->AddIntentRequestedHandler(bind(&ActivityWindow::RequestActivity, this, _1));

	mTitleNavigationRow->AddWidget(mBackButton.get());
	mTitleNavigationRow->AddWidget(mForwardButton.get());
	mTitleNavigationRow->AddWidget(mIntentBar.get());
	
	mTitleContainer->AddWidget(mTitleMainRow.get());
	mTitleContainer->AddWidget(mTitleNavigationRow.get());
	GetTitleSection()->SetInnerWidget(mTitleContainer.get());

	SetActivity(nullptr);
}

ActivityWindow::ActivityWindow(Station *station, unique_ptr<Activity> activity) :
	ActivityWindow(station)
{
	SetActivity(move(activity));
}

bool ActivityWindow::GetIsHidden() const
{
	return mIsHidden;
}

void ActivityWindow::SetIsHidden(bool isHidden)
{
	const auto oldIsHidden = exchange(mIsHidden, isHidden);
	
	if (oldIsHidden and !mIsHidden)
	{
		mStation->ShowActivityWindow(this);
		mIsHiddenChanged(oldIsHidden, mIsHidden);
	}
	else if (!oldIsHidden and mIsHidden)
	{
		mStation->HideActivityWindow(this);
		mIsHiddenChanged(oldIsHidden, mIsHidden);
	}
}

void ActivityWindow::Close()
{
	mStation->CloseActivityWindow(this);
}

utf8 ActivityWindow::GetTitle() const
{
	return mTitle;
}

void ActivityWindow::SetTitle(utf8 title)
{
	auto oldTitle = exchange(mTitle, move(title));

	mTitleLabel->SetValue(mTitle);
	mTitleChanged(oldTitle, mTitle);
}

Color ActivityWindow::GetAccentColor() const
{
	return mColor;
}

void ActivityWindow::SetAccentColor(Color accentColor)
{
	auto oldColor = exchange(mColor, accentColor);

	Window::SetAccentColor(mColor);
	mColorChanged(oldColor, accentColor);
}

void ActivityWindow::SetActivity(unique_ptr<Activity> activity)
{
	if (activity and activity->mWindow)
		throw logic_error("Activity already has a window.");

	mTitleChangedConnection.disconnect();
	mColorChangedConnection.disconnect();
	mIntentChangedConnection.disconnect();
	mWidgetChangedConnection.disconnect();

	mActivity = move(activity);

	if (mActivity)
	{
		mActivity->mWindow = this;
		mTitleChangedConnection = mActivity->AddTitleChangedHandler(bind(&ActivityWindow::SetTitle, this, _2));
		SetTitle(mActivity->GetTitle());

		mColorChangedConnection = mActivity->AddAccentColorChangedHandler(bind(&ActivityWindow::SetAccentColor, this, _2));
		SetAccentColor(mActivity->GetAccentColor());

		mIntentChangedConnection =
			mActivity->AddIntentChangedHandler
			(
				[this](auto &&oldIntent, auto &&newIntent)
				{
					mIntentBar->SetValue(newIntent);
				}
			);
		mIntentBar->SetValue(mActivity->GetIntent());

		mWidgetChangedConnection = mActivity->AddWidgetChangedHandler(bind((void (ActivityWindow::*)(Widget *))(&ActivityWindow::SetInnerWidget), this, _2));
		SetInnerWidget(mActivity->GetWidget());
	}
	else
	{
		SetTitle("null activity");
		SetInnerWidget(nullptr);
	}
}

void ActivityWindow::RequestActivity(ActivityIntent intent)
{
	SetActivity(mStation->AcquireActivity(move(intent)));
}
