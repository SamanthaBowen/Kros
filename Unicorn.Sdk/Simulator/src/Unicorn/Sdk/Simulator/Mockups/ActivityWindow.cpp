#include "ActivityWindow.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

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

	constexpr auto Grey = FromRgb(Rgb<uint8_t>(0x80, 0x80, 0x80));
}

ActivityWindow::ActivityWindow() :
	Window("Activity Window", Grey, nullptr)
{
	mTitleContainer = make_unique<LinearContainer>("Title Container", DirectionSpec::NextLine);
	mTitleMainRow = make_unique<LinearContainer>("Title Main Row", DirectionSpec::Next);

	mBackButton = make_unique<ProcedureButton>("Back Button");
	mBackButton->SetFaceWidget(make_unique<Label>("bbl", "<"));
	mForwardButton = make_unique<ProcedureButton>("Forward Button");
	mForwardButton->SetFaceWidget(make_unique<Label>("fbl", ">"));
	mCloseButton = make_unique<ProcedureButton>("Close Button");
	mCloseButton->SetFaceWidget(make_unique<Label>("cbl", "X"));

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

	mTitleMainRow->AddWidget(mBackButton.get());
	mTitleMainRow->AddWidget(mForwardButton.get());
	mTitleMainRow->AddWidget(mTitleLabel.get(), LinearContainer::AlongSizeMode::Max);
	mTitleMainRow->AddWidget(mCloseButton.get());

	mIntentBar = make_unique<ActivityIntentBar>();
	mIntentBar->SetValue(ActivityIntent({ "Mockups", "Scrollable Test" }));

	mTitleContainer->AddWidget(mTitleMainRow.get());
	mTitleContainer->AddWidget(mIntentBar.get());
	GetTitleSection()->SetInnerWidget(mTitleContainer.get());
}

ActivityWindow::ActivityWindow(unique_ptr<Activity> activity) :
	ActivityWindow()
{
	SetActivity(move(activity));
}

utf8 ActivityWindow::GetTitle() const
{
	return mTitleLabel->GetValue();
}

void ActivityWindow::SetActivity(unique_ptr<Activity> activity)
{
	mTitleChangedConnection.disconnect();
	mColorChangedConnection.disconnect();
	mIntentChangedConnection.disconnect();

	mActivity = move(activity);

	if (mActivity)
	{
		mTitleChangedConnection =
			mActivity->AddTitleChangedHandler
			(
				[this](auto &&oldTitle, auto &&newTitle)
				{
					mTitleLabel->SetValue(newTitle);
				}
			);
		mTitleLabel->SetValue(mActivity->GetTitle());

		mColorChangedConnection =
			mActivity->AddAccentColorChangedHandler
			(
				[this](auto &&oldColor, auto &&newColor)
				{
					SetAccentColor(newColor);
				}
			);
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

		SetInnerWidget(mActivity->GetWidget());
	}
	else
	{
		mTitleLabel->SetValue("null activity");
		SetInnerWidget(nullptr);
	}
}
