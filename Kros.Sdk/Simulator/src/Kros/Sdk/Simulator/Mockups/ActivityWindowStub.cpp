#define BOOST_BIND_NO_PLACEHOLDERS

#include "ActivityWindowStub.hpp"

#include <Unicorn/Aux/Graphics/Colors/Hsv.hpp>

#include <Unicorn/Xr/Sources/AdapterSource.hpp>
#include <Unicorn/Xr/Sources/SubpropertySource.hpp>
#include <Unicorn/Xr/Sources/StorageSource.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include "ActivityWindow.hpp"
#include "Station.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Reference;

ActivityWindowStub::ActivityWindowStub(ActivityWindow *value) :
	WrapperFeature("Activity Window Stub", make_shared<StorageSource<ActivityWindow *const>>(value)),
	mContainer(make_unique<LinearContainer>(DirectionSpec::Next)),
	mTitleLabel(mContainer->AddWidgetUnowned(make_unique<Label>(), LinearContainer::AlongSizeMode::Max)),
	mWindowIsHiddenSource
	(
		MakeSubpropertySource
		(
			GetSource(),
			bind(&ActivityWindow::GetIsHidden, _1), bind(&ActivityWindow::SetIsHidden, _1, _2),
			[this] (auto window, auto &&handler) { return window->AddIsHiddenChangedHandler(handler); }
		)
	),
	mIsHiddenButton
	(
		mContainer->AddWidgetUnowned
		(
			make_unique<ToggleButton>
			(
				"Is Hidden Button",
				mWindowIsHiddenSource
			)
		)
	),
	mIsHiddenButtonLabel
	(
		make_unique<Label>
		(
			"Is Hidden Button Label",
			make_shared<AdapterSource<utf8>>
			(
				mWindowIsHiddenSource,
				[](bool isHidden)
				{
					if (isHidden)
						return "[]";
					else
						return "-";
				}
			)
		)
	),
	mCloseButton
	(
		mContainer->AddWidgetUnowned
		(
			make_unique<ProcedureButton>
			(
				"Close Button",
				[this]()
				{
					if (auto valueOpt = TryGetValue())
					{
						(*valueOpt)->Close();
					}
				}
			)
		)
	)
{
	mIsHiddenButton->SetFaceWidget(mIsHiddenButtonLabel.get());
	mCloseButton->SetFaceWidget(make_unique<Label>("cbl", "X"));
	mInnerWidget->SetInnerWidget(mContainer.get());

	HandleValueChanged(TryGetValue());
}

void ActivityWindowStub::SetTitle(const utf8 &title)
{
	mTitleLabel->SetValue(title);
}

void ActivityWindowStub::SetAccentColor(const Color &accentColor)
{
	mColor = accentColor;
	UpdateEffectiveAccentColor();
}

void ActivityWindowStub::UpdateEffectiveAccentColor()
{
	const auto window = GetValue();
	const auto isHidden = window ? window->GetIsHidden() : false;

	Color color;

	if (isHidden)
	{
		// HACK: Write HSV<->RGB conversion code and use that instead of being hacky.
		/*
		auto color = mColor;
		Hsv<float> hsv = Rgb<float>(mColor.Red, mColor.Green, mColor.Blue);
		hsv.S /= 2;
		const auto rgb = Rgb<float>(hsv);
		color = Color(rgb.R, rgb.G, rgb.B);
		*/
		constexpr auto desaturation = 0.5;
		const auto avg = (mColor.Red + mColor.Green + mColor.Blue)/3;
		color =
			Color
			(
				desaturation * avg + (1 - desaturation)*mColor.Red,
				desaturation * avg + (1 - desaturation)*mColor.Green,
				desaturation * avg + (1 - desaturation)*mColor.Blue
			);
	}
	else
		color = mColor;

	mInnerWidget->SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Accent },
			StyleBlock
			{
				ColorStyleSpec
				{
					//ColoraSpec::Unspecified,	// Foreground
					color,			// Foreground	// HACK: For some reason, it won't correctly use accent color, probably because it's using the parent's accent color.
					//ColoraSpec::Unspecified,	// Background
					color,			// Background	// HACK: For some reason, it won't correctly use accent color, probably because it's using the parent's accent color.
					color			// Accent
				}
			}
		}
	);
}

void ActivityWindowStub::HandleValueChanged(const optional<ActivityWindow *> &oldValue, const optional<ActivityWindow *> &newValue)
{
	HandleValueChanged(newValue);
}

void ActivityWindowStub::HandleValueChanged(const optional<ActivityWindow *> &newValue)
{
	mTitleChangedConnection.disconnect();
	mColorChangedConnection.disconnect();
	mIsHiddenChangedConnection.disconnect();

	if (newValue and *newValue)
	{
		const auto window = *newValue;

		mTitleChangedConnection = window->AddTitleChangedHandler(bind(&ActivityWindowStub::SetTitle, this, _2));
		SetTitle(window->GetTitle());

		mColorChangedConnection = window->AddAccentColorChangedHandler(bind(&ActivityWindowStub::SetAccentColor, this, _2));
		SetAccentColor(window->GetAccentColor());

		mIsHiddenChangedConnection = window->AddIsHiddenChangedHandler(bind(&ActivityWindowStub::UpdateEffectiveAccentColor, this));
	}
	else
	{
		SetTitle("(no window)");
		SetAccentColor(Grey);
	}
}
