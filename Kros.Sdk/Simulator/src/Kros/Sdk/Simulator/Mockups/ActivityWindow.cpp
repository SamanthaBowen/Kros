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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "ActivityWindow.hpp"

#include <Kros/XrUi/Graphics/detail/FreeImagePicture.hpp>
#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Widgets/Features/PictureView.hpp>

#include "Station.hpp"
#include "VrActivity.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi::Graphics::detail;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;

ActivityWindow::ActivityWindow(Station *station) :
	Window("Activity Window", Grey, nullptr),
	mStation(station),
	mIsHidden(false)
{
	mTitleContainer = make_unique<LinearContainer>("Title Container", DirectionSpec::NextLine);
	mTitleMainRow = make_unique<LinearContainer>("Title Main Row", DirectionSpec::Next);
	mTitleNavigationRow = make_unique<LinearContainer>("Title Navigation Row", DirectionSpec::Next);

	mTitleContainer->SetSpecifiedSize(LogicalSizeSpec { SizeLengthContainerRatio(1.0), SizeLengthSpec::Auto });

	mIsFullspaceButton =
		make_unique<ToggleButton>
		(
			"Is Fullspace Button",
			make_shared<PropertySource<bool>>
			(
				bind(&ActivityWindow::GetIsFullspace, this), bind(&ActivityWindow::SetIsFullspace, this, _1),
				[this] (auto &&handler) { return AddIsFullspaceChangedHandler(handler); }
			)
		);

	{
		auto picture = make_shared<FreeImagePicture>("data/icons/Material/open_in_full-white.png");
		mIsFullspaceButton->SetFaceWidget(make_unique<PictureView>(move(picture)));
	}

	mIsFullspaceButton->SetSpecifiedIsPresented(false);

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

	mTitleLabel = make_unique<Label>("Window Title Label", "");
	mTitleLabel->SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Header1 },
			StyleBlock
			{
				LayoutStyleSpec
				{
					LogicalSizeSpec { SizeLengthContainerRatio(1.0), SizeLengthSpec::Auto },	// Size
					BoxThicknessSpec::Unspecified,												// Margin
					LogicalBoxThickness { { 1*cm, 1*cm }, { 0*cm, 0*cm }, { 0*cm, 0*cm } },		// Padding
				}
			}
		}
	);

	mTitleMainRow->SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec
			{
				BoxThicknessSpec::Unspecified,												// Margin
				LogicalBoxThickness { { 2*cm, 2*cm }, { 1*cm, 1*cm }, { 0*cm, 0*cm } },		// Padding
			},
			TextStyleSpec { 1.75*cm }
		}
	);

	mTitleMainRow->AddWidget(mTitleLabel.get());
	mTitleMainRow->AddWidget(mIsFullspaceButton.get());
	mTitleMainRow->AddWidget(mIsHiddenButton.get());
	mTitleMainRow->AddWidget(mCloseButton.get());

	mHistoryBar = make_unique<ActivityHistoryBar>();
	mHistoryBarBackRequestedConnection =
		mHistoryBar->AddBackRequestedHandler(bind(&ActivityWindow::RequestBack, this));
	mHistoryBarForwardRequestedConnection =
		mHistoryBar->AddForwardRequestedHandler(bind(&ActivityWindow::RequestForward, this));

	mHistoryBar->SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 0*cm, 1*cm }, { 0*cm, 0*cm }, { 0*cm, 0*cm } },	// Padding
			}
		}
	);

	mIntentBar = make_unique<ActivityIntentBar>();
	mIntentBar->SetValue(ActivityIntent({ "Welcome" }));

	mIntentBarIntentRequestedConnection =
		mIntentBar->AddIntentRequestedHandler(bind(&ActivityWindow::RequestActivity, this, _1));

	mIntentBar->SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 1*cm, 0*cm }, { 0*cm, 0*cm }, { 0*cm, 0*cm } },	// Padding
			}
		}
	);

	mActionBar = make_unique<ActivityActionBar>();

	mActionBar->AddIsEmptyChangedHandler([this] (auto isEmpty) { SetActionBarIsVisible(!isEmpty); });
	SetActionBarIsVisible(!mActionBar->GetIsEmpty());

	mTitleNavigationRow->AddWidget(mHistoryBar.get());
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

Station *ActivityWindow::GetStation()
{
	return mStation;
}

bool ActivityWindow::GetIsFullspace() const
{
	if (const VrActivity *activityVr = dynamic_cast<const VrActivity *>(mActivity.get()))
		return activityVr->GetIsFullspace();
	else
		return false;
}

void ActivityWindow::SetIsFullspace(bool isFullspace)
{
	if (VrActivity *activityVr = dynamic_cast<VrActivity *>(mActivity.get()))
	{
		const auto oldIsFullspace = activityVr->GetIsFullspace();
		activityVr->SetIsFullspace(isFullspace);

		if (oldIsFullspace != isFullspace)
			mIsFullspaceChanged(oldIsFullspace, isFullspace);
	}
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
		SetIsFullspace(false);
		mStation->HideActivityWindow(this);
		mIsHiddenChanged(oldIsHidden, mIsHidden);
	}
}

void ActivityWindow::Close()
{
	SetIsFullspace(false);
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

void ActivityWindow::SetActionBarIsVisible(bool actionBarIsVisible)
{
	if (actionBarIsVisible)
		mTitleContainer->AddWidget(mActionBar.get());
	else
		mTitleContainer->RemoveWidget(mActionBar.get());
}

void ActivityWindow::SetActivityImpl(unique_ptr<Activity> activity)
{
	if (activity and activity->GetWindow())
		throw logic_error("Activity already has a window.");

	mTitleChangedConnection.disconnect();
	mColorChangedConnection.disconnect();
	mIntentChangedConnection.disconnect();
	mWidgetChangedConnection.disconnect();
	mActionSetAddedConnection.disconnect();

	mActionBar->Clear();

	SetIsFullspace(false);
	mActivity = move(activity);

	if (mActivity)
	{
		mActivity->SetWindow(this);
		mTitleChangedConnection = mActivity->AddTitleChangedHandler(bind(&ActivityWindow::SetTitle, this, _2));
		SetTitle(mActivity->GetTitle());

		mColorChangedConnection = mActivity->AddAccentColorChangedHandler(bind(&ActivityWindow::SetAccentColor, this, _2));
		SetAccentColor(mActivity->GetAccentColor());

		mIsFullspaceButton->SetSpecifiedIsPresented(dynamic_cast<const VrActivity *>(mActivity.get()));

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

		mActionSetAddedConnection = mActivity->AddActionSetAddedHandler
		(
			[this](auto actionSet)
			{
				mActionBar->Add(actionSet);
			}
		);

		for (auto actionSet : mActivity->mActionSets)
			mActionBar->Add(actionSet);
	}
	else
	{
		SetTitle("null activity");
		mIsFullspaceButton->SetSpecifiedIsPresented(false);
		SetInnerWidget(nullptr);
	}
}

void ActivityWindow::RequestActivityImpl(ActivityIntent intent)
{
	SetActivityImpl(mStation->AcquireActivity(move(intent)));
}

void ActivityWindow::SetActivity(std::unique_ptr<Activity> activity)
{
	mHistoryForward.clear();
	SetActivityImpl(move(activity));

	if (mActivity)
	{
		if (auto historyCurrent = exchange(mHistoryCurrent, mActivity->GetIntent()))
			mHistoryBackward.push_front(move(*historyCurrent));
	}

	UpdateHistoryBar();
}

void ActivityWindow::RequestActivity(ActivityIntent intent)
{
	mHistoryForward.clear();
	RequestActivityImpl(intent);

	if (mActivity)
	{
		if (auto historyCurrent = exchange(mHistoryCurrent, mActivity->GetIntent()))
			mHistoryBackward.push_front(move(*historyCurrent));
	}

	UpdateHistoryBar();
}

void ActivityWindow::RequestBack()
{
	if (!mHistoryBackward.empty())
	{
		if (auto historyCurrent = exchange(mHistoryCurrent, mHistoryBackward.front()))
			mHistoryForward.push_front(move(*historyCurrent));
		mHistoryBackward.pop_front();

		RequestActivityImpl(*mHistoryCurrent);
	}

	UpdateHistoryBar();
}

void ActivityWindow::RequestForward()
{
	if (!mHistoryForward.empty())
	{
		if (auto historyCurrent = exchange(mHistoryCurrent, mHistoryForward.front()))
			mHistoryBackward.push_front(move(*historyCurrent));
		mHistoryForward.pop_front();

		RequestActivityImpl(*mHistoryCurrent);
	}

	UpdateHistoryBar();
}

void ActivityWindow::UpdateHistoryBar()
{
	mHistoryBar->Update(!mHistoryBackward.empty(), !mHistoryForward.empty());
}
