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

#ifndef Kros_Sdk_Simulator_Mockups_ActivityIntentBar_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityIntentBar_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>
#include <Kros/XrUi/Widgets/Features/WrapperFeature.hpp>

#include "ActivityIntent.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	//! \brief The section of the ActivityWindow where the current Intent is presented.
	class ActivityIntentBar :
		public XrUi::Widgets::Features::WrapperFeature<ActivityIntent, XrUi::Widgets::Containers::LinearContainer>
	{
		public:
			ActivityIntentBar();
			ActivityIntentBar(std::shared_ptr<XrUi::Sources::Source<ActivityIntent>> source);

			template <typename Handler>
			boost::signals2::connection AddIntentRequestedHandler(Handler &&handler);
		private:
			boost::signals2::signal<void (const ActivityIntent &intent)> mIntentRequested;

			std::vector<XrUi::Widgets::Widget*> mPathSegmentWidgetsBySegmentIndex;
			std::vector<XrUi::Widgets::Features::Label*> mPathSeparatorsBySegmentIndex;

			virtual void HandleValueChanged(const std::optional<ActivityIntent> &oldValue, const std::optional<ActivityIntent> &newValue) override;

			void OnIntentRequested(const ActivityIntent &intent);
	};

	template <typename Handler>
	inline boost::signals2::connection ActivityIntentBar::AddIntentRequestedHandler(Handler &&handler)
	{
		return mIntentRequested.connect(std::forward<Handler>(handler));
	}
}

#endif
