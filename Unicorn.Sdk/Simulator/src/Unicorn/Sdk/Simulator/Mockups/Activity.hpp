#ifndef Unicorn_Sdk_Simulator_Mockups_Activity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activity_hpp

#include <Unicorn/Xr/Widgets/Widget.hpp>
#include "ActivityIntent.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class Activity
	{
		public:
			Activity(std::unique_ptr<Xr::Widgets::Widget> widget);
			Activity(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, ActivityIntent intent, std::unique_ptr<Xr::Widgets::Widget> widget);

			Utils::Text::utf8 GetTitle() const;
			void SetTitle(Utils::Text::utf8 title);

			template <typename Handler>
			boost::signals2::connection AddTitleChangedHandler(Handler &&handler);

			Aux::Graphics::Colors::Color GetAccentColor() const;
			void SetAccentColor(Aux::Graphics::Colors::Color accentColor);

			template <typename Handler>
			boost::signals2::connection AddAccentColorChangedHandler(Handler &&handler);

			ActivityIntent GetIntent() const;
			void SetIntent(ActivityIntent intent);

			template <typename Handler>
			boost::signals2::connection AddIntentChangedHandler(Handler &&handler);

			Xr::Widgets::Widget *GetWidget() const;
		private:
			Utils::Text::utf8 mTitle;
			Aux::Graphics::Colors::Color mColor;
			ActivityIntent mIntent;
			std::unique_ptr<Xr::Widgets::Widget> mWidget;

			boost::signals2::signal<void (const Utils::Text::utf8 &oldTitle, const Utils::Text::utf8 &newTitle)> mTitleChanged;
			boost::signals2::signal<void (const Aux::Graphics::Colors::Color &oldAccentColor, const Aux::Graphics::Colors::Color &newAccentColor)> mColorChanged;
			boost::signals2::signal<void (const ActivityIntent &oldIntent, const ActivityIntent &newIntent)> mIntentChanged;
	};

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
}

#endif
