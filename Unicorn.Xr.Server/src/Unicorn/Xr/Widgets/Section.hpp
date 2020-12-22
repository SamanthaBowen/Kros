#ifndef Unicorn_Xr_Widgets_Section_hpp
#define Unicorn_Xr_Widgets_Section_hpp

#include "Widget.hpp"
#include "Containers/FilledContainer.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Plane;
}

namespace Unicorn::Xr::Widgets
{
	/*!
		\brief Holds a Widget in front of a panel.

		Using Styles with this is a good way to visually distinguish different sections of an interface.
	*/
	class Section :
		public Widget
	{
		public:
			Section();
			Section(Utils::Text::utf8 name);
			Section(Widget *inner);
			Section(std::shared_ptr<Widget> inner);
			Section(std::unique_ptr<Widget> inner);
			Section(Utils::Text::utf8 name, Widget *inner);
			Section(Utils::Text::utf8 name, std::shared_ptr<Widget> inner);
			Section(Utils::Text::utf8 name, std::unique_ptr<Widget> inner);

			template <typename W>
			Section(std::unique_ptr<W> inner);

			virtual ~Section();

			void SetInnerWidget(Widget *innerWidget);
			void SetInnerWidget(std::shared_ptr<Widget> innerWidget);
			void SetInnerWidget(std::unique_ptr<Widget> innerWidget);

			template <typename W>
			void SetInnerWidget(std::unique_ptr<W> innerWidget);

			template<typename W>
			std::unique_ptr<W> &&SetInnerWidgetUnowned(std::unique_ptr<W> &&innerWidget);
		protected:
			std::unique_ptr<Containers::FilledContainer> mContainer;
			Widget *mInnerWidget;
			std::unique_ptr<Xr::detail::Parts::Plane> mBack;
			boost::signals2::scoped_connection mContainerSizeConstraintsChangedConnection;

			virtual void HandleSizeChanged(const boost::qvm::vec<Geometry::Length, 3> &oldSize, const boost::qvm::vec<Geometry::Length, 3> &newSize) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
	};

	template <typename W>
	Section::Section(std::unique_ptr<W> inner) :
		Section(std::unique_ptr<Widget>(std::move(inner)))
	{
	}

	template <typename W>
	void Section::SetInnerWidget(std::unique_ptr<W> innerWidget)
	{
		return SetInnerWidget(std::unique_ptr<Widget>(std::move(innerWidget)));
	}

	template<typename W>
	inline std::unique_ptr<W> &&Section::SetInnerWidgetUnowned(std::unique_ptr<W> &&innerWidget)
	{
		SetInnerWidget(innerWidget.get());
		return std::move(innerWidget);
	}
}

#endif
