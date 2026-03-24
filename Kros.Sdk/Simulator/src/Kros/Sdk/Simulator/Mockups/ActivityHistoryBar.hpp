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

#ifndef Kros_Sdk_Simulator_Mockups_ActivityHistoryBar_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityHistoryBar_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "ActivityIntent.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	// TODO: Make this a Feature of ActivityHistory or whatever.
	//! \brief The section of the ActivityWindow where the Intent history can be navigated.
	class ActivityHistoryBar :
		public XrUi::Widgets::Containers::LinearContainer
	{
		public:
			ActivityHistoryBar();

			void Update(bool isBackAvailable, bool isForwardAvailable);

			template <typename Handler>
			boost::signals2::connection AddBackRequestedHandler(Handler &&handler);

			template <typename Handler>
			boost::signals2::connection AddForwardRequestedHandler(Handler &&handler);
		private:
			boost::signals2::signal<void ()> mBackRequested;
			boost::signals2::signal<void ()> mForwardRequested;

			bool mIsBackAvailable;
			bool mIsForwardAvailable;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mBackButton;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mForwardButton;

			void OnBackRequested();
			void OnForwardRequested();
	};

	template <typename Handler>
	inline boost::signals2::connection ActivityHistoryBar::AddBackRequestedHandler(Handler &&handler)
	{
		return mBackRequested.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ActivityHistoryBar::AddForwardRequestedHandler(Handler &&handler)
	{
		return mForwardRequested.connect(std::forward<Handler>(handler));
	}
}

#endif
