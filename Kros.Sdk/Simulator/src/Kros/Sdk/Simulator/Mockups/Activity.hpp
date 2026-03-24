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

#ifndef Kros_Sdk_Simulator_Mockups_Activity_hpp
#define Kros_Sdk_Simulator_Mockups_Activity_hpp

#include <unordered_set>
#include <Kros/Aux/Input/ActionSet.hpp>
#include <Kros/XrUi/Widgets/Widget.hpp>
#include "ActivityIntent.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	class ActivityWindow;

	//! \brief Represents an interaction between the user and a resource.
	class Activity
	{
		friend ActivityWindow;

		public:
			Activity();
			Activity(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, ActivityIntent intent);
			Activity(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, ActivityIntent intent, std::unique_ptr<XrUi::Widgets::Widget> widget);

			virtual ~Activity() = default;

			ActivityWindow *GetWindow();

			template <typename Handler>
			boost::signals2::connection AddWindowChangedHandler(Handler &&handler);

			Utils::Text::utf8 GetTitle() const;

			template <typename Handler>
			boost::signals2::connection AddTitleChangedHandler(Handler &&handler);

			Aux::Graphics::Colors::Color GetAccentColor() const;

			template <typename Handler>
			boost::signals2::connection AddAccentColorChangedHandler(Handler &&handler);

			ActivityIntent GetIntent() const;
			void SetIntent(ActivityIntent intent);

			template <typename Handler>
			boost::signals2::connection AddIntentChangedHandler(Handler &&handler);

			XrUi::Widgets::Widget *GetWidget() const;

			template <typename Handler>
			boost::signals2::connection AddWidgetChangedHandler(Handler &&handler);

			template <typename Handler>
			boost::signals2::connection AddActionSetAddedHandler(Handler &&handler);
		protected:
			void SetTitle(Utils::Text::utf8 title);
			void SetAccentColor(Aux::Graphics::Colors::Color accentColor);
			void SetWidget(XrUi::Widgets::Widget *widget);
			void SetWidget(std::shared_ptr<XrUi::Widgets::Widget> widget);
			void SetWidget(std::unique_ptr<XrUi::Widgets::Widget> widget);

			template <typename T>
			void SetWidget(std::unique_ptr<T> widget);

			void AddActionSet(Aux::Input::ActionSet actionSet);
		private:
			ActivityWindow *mWindow;
			Utils::Text::utf8 mTitle;
			Aux::Graphics::Colors::Color mColor;
			ActivityIntent mIntent;
			XrUi::Widgets::Widget *mWidget;
			std::shared_ptr<XrUi::Widgets::Widget> mWidgetShared;
			std::unordered_set<Aux::Input::ActionSet> mActionSets;

			boost::signals2::signal<void (ActivityWindow *oldWindow, ActivityWindow *newWindow)> mWindowChanged;
			boost::signals2::signal<void (const Utils::Text::utf8 &oldTitle, const Utils::Text::utf8 &newTitle)> mTitleChanged;
			boost::signals2::signal<void (const Aux::Graphics::Colors::Color &oldAccentColor, const Aux::Graphics::Colors::Color &newAccentColor)> mColorChanged;
			boost::signals2::signal<void (const ActivityIntent &oldIntent, const ActivityIntent &newIntent)> mIntentChanged;
			boost::signals2::signal<void (XrUi::Widgets::Widget *oldWidget, XrUi::Widgets::Widget *newWidget)> mWidgetChanged;
			boost::signals2::signal<void (Aux::Input::ActionSet actionSet)> mActionSetAdded;

			void SetWindow(ActivityWindow *window);

			virtual void HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow) {}
	};

	template <typename Handler>
	boost::signals2::connection Activity::AddWindowChangedHandler(Handler &&handler)
	{
		return mWindowChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Activity::AddTitleChangedHandler(Handler &&handler)
	{
		return mTitleChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Activity::AddAccentColorChangedHandler(Handler &&handler)
	{
		return mColorChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Activity::AddIntentChangedHandler(Handler &&handler)
	{
		return mIntentChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Activity::AddWidgetChangedHandler(Handler &&handler)
	{
		return mWidgetChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Activity::AddActionSetAddedHandler(Handler &&handler)
	{
		return mActionSetAdded.connect(std::forward<Handler>(handler));
	}

	template <typename T>
	void Activity::SetWidget(std::unique_ptr<T> widget)
	{
		SetWidget(std::unique_ptr<XrUi::Widgets::Widget>(move(widget)));
	}
}

#include "ActivityWindow.hpp"

#endif
