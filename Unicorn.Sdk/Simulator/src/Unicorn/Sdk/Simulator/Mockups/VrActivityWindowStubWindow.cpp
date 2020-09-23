#include "VrActivityWindowStubWindow.hpp"

#include <Unicorn/Xr/Graphics/detail/FreeImagePicture.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>
#include <Unicorn/Xr/Widgets/Features/PictureView.hpp>

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::Graphics::detail;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;

VrActivityWindowStubWindow::VrActivityWindowStubWindow(ActivityWindow *activityWindow) :
	mActivityWindow(activityWindow),
	mTitleContainer(make_unique<LinearContainer>("Title Container", DirectionSpec::Next)),
	mTitleLabel
	(
		mTitleContainer->AddWidgetUnowned
		(
			make_unique<Label>
			(
				make_shared<PropertySource<utf8>>
				(
					bind(&ActivityWindow::GetTitle, mActivityWindow), nullptr,
					[this] (auto &&handler) { return mActivityWindow->AddTitleChangedHandler(handler); }
				)
			),
			LinearContainer::AlongSizeMode::Max
		)
	),
	mWindowIsFullspaceSource
	(
		make_shared<PropertySource<bool>>
		(
			bind(&ActivityWindow::GetIsFullspace, mActivityWindow), bind(&ActivityWindow::SetIsFullspace, mActivityWindow, _1),
			[this] (auto &&handler) { return mActivityWindow->AddIsFullspaceChangedHandler(handler); }
		)
	),
	mWindowIsHiddenSource
	(
		make_shared<PropertySource<bool>>
		(
			bind(&ActivityWindow::GetIsHidden, mActivityWindow), bind(&ActivityWindow::SetIsHidden, mActivityWindow, _1),
			[this] (auto &&handler) { return mActivityWindow->AddIsHiddenChangedHandler(handler); }
		)
	),
	mIsFullspaceButton
	(
		mTitleContainer->AddWidgetUnowned
		(
			make_unique<ToggleButton>
			(
				"Is Fullspace Button",
				mWindowIsFullspaceSource,
				make_unique<PictureView>(make_shared<FreeImagePicture>("data/icons/Material/open_in_full-white.png"))
			)
		)
	),
	mIsHiddenButton
	(
		mTitleContainer->AddWidgetUnowned
		(
			make_unique<ToggleButton>
			(
				"Is Hidden Button",
				mWindowIsHiddenSource,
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
			)
		)
	),
	mCloseButton
	(
		mTitleContainer->AddWidgetUnowned
		(
			make_unique<ProcedureButton>
			(
				"Close Button",
				bind(&ActivityWindow::Close, mActivityWindow),
				make_unique<Label>("cbl", "X")
			)
		)
	)
{
	GetTitleSection()->SetInnerWidget(mTitleContainer.get());

	mColorChangedConnection = mActivityWindow->AddAccentColorChangedHandler([this](const auto &o, const auto &n) { SetAccentColor(n); });
	SetAccentColor(mActivityWindow->GetAccentColor());
}
