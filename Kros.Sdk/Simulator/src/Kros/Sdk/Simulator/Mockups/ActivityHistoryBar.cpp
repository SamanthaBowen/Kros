#include "ActivityHistoryBar.hpp"

#include <Unicorn/Xr/Widgets/Features/Label.hpp>

using namespace std;

using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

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
