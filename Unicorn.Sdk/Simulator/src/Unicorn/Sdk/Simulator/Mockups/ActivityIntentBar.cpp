#include "ActivityIntentBar.hpp"

#include <Unicorn/Xr/Sources/StorageSource.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

ActivityIntentBar::ActivityIntentBar() :
	ActivityIntentBar(make_shared<StorageSource<ActivityIntent>>(ActivityIntent({ "Blank" })))
{
}

ActivityIntentBar::ActivityIntentBar(shared_ptr<Source<ActivityIntent>> source) :
	WrapperFeature("Activity Intent Bar", move(source), make_unique<LinearContainer>(DirectionSpec::Next))
{
}

void ActivityIntentBar::HandleValueChanged(const optional<ActivityIntent> &oldValue, const optional<ActivityIntent> &newValue)
{
	const auto &segmentsContainer = mInnerWidget;

	size_t firstChangeIndex;

	if (newValue)
	{
		const auto &newPathSegments = newValue->GetResource();

		if (oldValue)
		{
			const auto &oldPathSegments = oldValue->GetResource();

			firstChangeIndex = min(oldPathSegments.size(), newPathSegments.size());

			for (size_t i = 0; i < firstChangeIndex; ++i)
			{
				if (oldPathSegments[i] != newPathSegments[i])
				{
					firstChangeIndex = i;
					break;
				}
			}
		}
		else
			firstChangeIndex = 0;
	}
	else
		firstChangeIndex = 0;

	// Remove out-of-date segment widgets.
	for (size_t i = firstChangeIndex; i < mPathSegmentWidgetsBySegmentIndex.size(); ++i)
	{
		const auto segmentWidget = mPathSegmentWidgetsBySegmentIndex[i];

		if (segmentWidget)
			segmentsContainer->RemoveWidget(segmentWidget);

		if (0 < i and i - 1 < mPathSeparatorsBySegmentIndex.size())
		{
			const auto separator = mPathSeparatorsBySegmentIndex[i - 1];

			if (separator)
				segmentsContainer->RemoveWidget(separator);
		}
	}
	mPathSeparatorsBySegmentIndex.erase(mPathSeparatorsBySegmentIndex.begin() + firstChangeIndex, mPathSeparatorsBySegmentIndex.end());
	if (0 < firstChangeIndex)
		mPathSegmentWidgetsBySegmentIndex.erase(mPathSegmentWidgetsBySegmentIndex.begin() + firstChangeIndex - 1, mPathSegmentWidgetsBySegmentIndex.end());
	else
		mPathSegmentWidgetsBySegmentIndex.clear();

	// Add new segment widgets.
	if (newValue)
	{
		const auto &newPathSegments = newValue->GetResource();

		mPathSegmentWidgetsBySegmentIndex.erase(mPathSegmentWidgetsBySegmentIndex.begin() + firstChangeIndex, mPathSegmentWidgetsBySegmentIndex.end());

		for (size_t i = firstChangeIndex; i < newPathSegments.size(); ++i)
		{
			if (0 < i)
			{
				auto preSeparator = make_unique<Label>("l", "/");

				mPathSeparatorsBySegmentIndex.push_back(preSeparator.get());
				segmentsContainer->AddWidget(move(preSeparator));
			}

			auto segmentWidget =
				make_unique<ProcedureButton>
				(
					bind
					(
						&ActivityIntentBar::OnIntentRequested,
						this,
						ActivityIntent(vector<utf8>(newPathSegments.begin(), newPathSegments.begin() + i + 1))
					)
				);
			segmentWidget->SetFaceWidget(make_unique<Label>("l", newPathSegments[i]));

			mPathSegmentWidgetsBySegmentIndex.push_back(segmentWidget.get());
			segmentsContainer->AddWidget(move(segmentWidget));
		}
	}
}

void ActivityIntentBar::OnIntentRequested(const ActivityIntent &intent)
{
	mIntentRequested(intent);
}
