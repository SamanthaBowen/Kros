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

#include "VrActivityWindowStubWindow.hpp"

#include <Kros/XrUi/Graphics/detail/FreeImagePicture.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Widgets/Features/PictureView.hpp>

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi::Graphics::detail;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;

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
			)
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
	mTitleContainer->SetSpecifiedStyle({ LayoutStyleSpec { LogicalSizeSpec { SizeLengthContainerRatio(1), SizeLengthSpecOption::Unspecified } } });
	mTitleLabel->SetSpecifiedStyle({ StyleTag::Header1 });

	GetTitleSection()->SetInnerWidget(mTitleContainer.get());

	mColorChangedConnection = mActivityWindow->AddAccentColorChangedHandler([this](const auto &o, const auto &n) { SetAccentColor(n); });
	SetAccentColor(mActivityWindow->GetAccentColor());
}
