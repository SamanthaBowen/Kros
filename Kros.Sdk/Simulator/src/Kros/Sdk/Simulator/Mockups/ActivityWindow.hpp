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

#ifndef Kros_Sdk_Simulator_Mockups_ActivityWindow_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityWindow_hpp

#include <deque>

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "ActivityActionBar.hpp"
#include "ActivityHistoryBar.hpp"
#include "ActivityIntentBar.hpp"
#include "Window.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	class Activity;
	class ActivityWindowStub;
	class Station;

	//! \brief A Window that presents an Activity.
	class ActivityWindow :
		public Window
	{
		friend ActivityWindowStub;

		public:
			ActivityWindow(Station *station);
			ActivityWindow(Station *station, std::unique_ptr<Activity> activity);

			Station *GetStation();

			bool GetIsFullspace() const;
			void SetIsFullspace(bool isFullspace);

			template <typename Handler>
			boost::signals2::connection AddIsFullspaceChangedHandler(Handler &&handler);

			bool GetIsHidden() const;
			void SetIsHidden(bool isHidden);

			template <typename Handler>
			boost::signals2::connection AddIsHiddenChangedHandler(Handler &&handler);

			void Close();

			Utils::Text::utf8 GetTitle() const;

			template <typename Handler>
			boost::signals2::connection AddTitleChangedHandler(Handler &&handler);

			Aux::Graphics::Colors::Color GetAccentColor() const;

			template <typename Handler>
			boost::signals2::connection AddAccentColorChangedHandler(Handler &&handler);

			void SetActivity(std::unique_ptr<Activity> activity);
			void RequestActivity(ActivityIntent intent);
			void RequestBack();
			void RequestForward();
		private:
			Station *mStation;
			bool mIsHidden;
			Utils::Text::utf8 mTitle;
			Aux::Graphics::Colors::Color mColor;

			// HACK: We would use std::stack, except we need clear(), so we treat the front of the deque as the top of the stack.
			std::deque<ActivityIntent> mHistoryBackward;
			std::optional<ActivityIntent> mHistoryCurrent;
			std::deque<ActivityIntent> mHistoryForward;

			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mTitleContainer;
			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mTitleMainRow;
			std::unique_ptr<XrUi::Widgets::Features::Label> mTitleLabel;
			std::unique_ptr<XrUi::Widgets::Features::ToggleButton> mIsFullspaceButton;
			std::unique_ptr<XrUi::Widgets::Features::ToggleButton> mIsHiddenButton;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mCloseButton;
			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mTitleNavigationRow;
			std::unique_ptr<ActivityHistoryBar> mHistoryBar;
			std::unique_ptr<ActivityIntentBar> mIntentBar;
			std::unique_ptr<ActivityActionBar> mActionBar;

			boost::signals2::signal<void (bool oldIsHidden, bool newIsHidden)> mIsFullspaceChanged;
			boost::signals2::signal<void (bool oldIsHidden, bool newIsHidden)> mIsHiddenChanged;
			boost::signals2::signal<void (const Utils::Text::utf8 &oldTitle, const Utils::Text::utf8 &newTitle)> mTitleChanged;
			boost::signals2::signal<void (const Aux::Graphics::Colors::Color &oldColor, const Aux::Graphics::Colors::Color &newColor)> mColorChanged;

			boost::signals2::scoped_connection mHistoryBarBackRequestedConnection;
			boost::signals2::scoped_connection mHistoryBarForwardRequestedConnection;
			boost::signals2::scoped_connection mIntentBarIntentRequestedConnection;

			std::unique_ptr<Activity> mActivity;
			boost::signals2::scoped_connection mTitleChangedConnection;
			boost::signals2::scoped_connection mColorChangedConnection;
			boost::signals2::scoped_connection mIntentChangedConnection;
			boost::signals2::scoped_connection mWidgetChangedConnection;
			boost::signals2::scoped_connection mActionSetAddedConnection;

			void SetTitle(Utils::Text::utf8 title);
			void SetAccentColor(Aux::Graphics::Colors::Color accentColor);

			void SetActionBarIsVisible(bool actionBarIsVisible);

			void SetActivityImpl(std::unique_ptr<Activity> activity);
			void RequestActivityImpl(ActivityIntent intent);

			void UpdateHistoryBar();
	};

	template <typename Handler>
	inline boost::signals2::connection ActivityWindow::AddIsFullspaceChangedHandler(Handler &&handler)
	{
		return mIsFullspaceChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ActivityWindow::AddIsHiddenChangedHandler(Handler &&handler)
	{
		return mIsHiddenChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ActivityWindow::AddTitleChangedHandler(Handler &&handler)
	{
		return mTitleChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ActivityWindow::AddAccentColorChangedHandler(Handler &&handler)
	{
		return mColorChanged.connect(std::forward<Handler>(handler));
	}
}

#include "Activity.hpp"
#include "Station.hpp"

#endif
