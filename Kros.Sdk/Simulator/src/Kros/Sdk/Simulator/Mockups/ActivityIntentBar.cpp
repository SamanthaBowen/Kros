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

#include "ActivityIntentBar.hpp"

#include <Kros/XrUi/Sources/StorageSource.hpp>

using namespace std;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;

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
		const auto &newPathSegments = newValue->GetResource().GetPathSegments();

		if (oldValue)
		{
			const auto &oldPathSegments = oldValue->GetResource().GetPathSegments();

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
	mPathSegmentWidgetsBySegmentIndex.erase(mPathSegmentWidgetsBySegmentIndex.begin() + firstChangeIndex, mPathSegmentWidgetsBySegmentIndex.end());
	if (0 < firstChangeIndex)
		mPathSeparatorsBySegmentIndex.erase(mPathSeparatorsBySegmentIndex.begin() + firstChangeIndex - 1, mPathSeparatorsBySegmentIndex.end());
	else
		mPathSeparatorsBySegmentIndex.clear();

	// Add new segment widgets.
	if (newValue)
	{
		const auto &newPathSegments = newValue->GetResource().GetPathSegments();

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
