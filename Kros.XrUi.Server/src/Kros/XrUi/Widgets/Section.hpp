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

#ifndef Kros_XrUi_Widgets_Section_hpp
#define Kros_XrUi_Widgets_Section_hpp

#include "Widget.hpp"
#include "Containers/FilledContainer.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Plane;
}

namespace Kros::XrUi::Widgets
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

			template <typename W>
			Section(Utils::Text::utf8 name, std::unique_ptr<W> inner);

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
			std::unique_ptr<XrUi::detail::Parts::Plane> mBack;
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
	Section::Section(Utils::Text::utf8 name, std::unique_ptr<W> inner) :
		Section(std::move(name), std::unique_ptr<Widget>(std::move(inner)))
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
