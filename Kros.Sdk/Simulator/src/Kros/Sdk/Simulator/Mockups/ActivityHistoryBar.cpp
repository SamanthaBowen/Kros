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

#include "ActivityHistoryBar.hpp"

#include <Kros/XrUi/Widgets/Features/Label.hpp>

using namespace std;

using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;

ActivityHistoryBar::ActivityHistoryBar() :
	LinearContainer(DirectionSpec::Next),
	mIsBackAvailable(false),
	mIsForwardAvailable(false),
	mBackButton(make_unique<ProcedureButton>("Back Button", bind(&ActivityHistoryBar::OnBackRequested, this))),
	mForwardButton(make_unique<ProcedureButton>("Forward Button", bind(&ActivityHistoryBar::OnForwardRequested, this)))
{
	mBackButton->SetFaceWidget(make_unique<Label>("bbl", "<"));
	mForwardButton->SetFaceWidget(make_unique<Label>("fbl", ">"));
}

void ActivityHistoryBar::Update(bool isBackAvailable, bool isForwardAvailable)
{
	if (!mIsBackAvailable and isBackAvailable)
	{
		AddWidget(mBackButton.get(), 0);
		mIsBackAvailable = isBackAvailable;
	}
	else if (mIsBackAvailable and !isBackAvailable)
	{
		RemoveWidget(mBackButton.get());
		mIsBackAvailable = isBackAvailable;
	}

	if (!mIsForwardAvailable and isForwardAvailable)
	{
		AddWidget(mForwardButton.get(), GetWidgetCount());
		mIsForwardAvailable = isForwardAvailable;
	}
	else if (mIsForwardAvailable and !isForwardAvailable)
	{
		RemoveWidget(mForwardButton.get());
		mIsForwardAvailable = isForwardAvailable;
	}
}

void ActivityHistoryBar::OnBackRequested()
{
	mBackRequested();
}

void ActivityHistoryBar::OnForwardRequested()
{
	mForwardRequested();
}
