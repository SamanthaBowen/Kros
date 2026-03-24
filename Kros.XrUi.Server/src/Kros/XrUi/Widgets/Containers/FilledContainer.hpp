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

#ifndef Kros_XrUi_Widgets_Containers_FilledContainer_hpp
#define Kros_XrUi_Widgets_Containers_FilledContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/Geometry/Box.hpp"
#include "SimpleContainer.hpp"
#include "detail/SizeAllocation.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	//! \brief Container that only contains one Widget which fills the container.
	class FilledContainer :
		public SimpleContainer
	{
		public:
			FilledContainer();
			FilledContainer(Utils::Text::utf8 name);
			FilledContainer(Widget* widget);
			FilledContainer(std::unique_ptr<Widget> widget);
			virtual ~FilledContainer();

			/*!
				\brief Set a widget for this container.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget);

			/*!
				\brief Set a widget for this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget);

			/*!
				\brief Set a widget for this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			void AddWidget(std::unique_ptr<Widget> widget);

			template <typename W>
			void AddWidget(std::unique_ptr<W> widget);

			//! \brief Set a widget for this container without taking ownership of the widget.
			template <typename W, typename... Args>
			void AddWidgetUnowned(const std::unique_ptr<W> &widget, Args &&... args);

			virtual void RemoveWidget(Widget *widget) override;
		private:
			boost::qvm::vec<detail::MaxSizeAllocation, 3> mSizeAllocations;

			void AddWidgetImpl(Widget *widget);
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget);

			virtual void HandleWidgetReleased(Widget *widget) override;

			void UpdateWidgetRules(Widget *widget);

			virtual void UpdateLayoutWidgetConstraints(const Widget *widget) override;
			virtual void UpdateLayoutTotalConstraints() override;
			virtual void UpdateLayoutSizes() override;
			virtual void UpdateLayoutPlacements() override;
	};

	inline Widget *FilledContainer::AddWidget(Widget *widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline const std::shared_ptr<Widget> &FilledContainer::AddWidget(const std::shared_ptr<Widget> &widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline void FilledContainer::AddWidget(std::unique_ptr<Widget> widget)
	{
		// TODO: Use AddEntity(unique_ptr).
		AddWidget(std::shared_ptr<Widget>(move(widget)));
	}

	template <typename W>
	inline void FilledContainer::AddWidget(std::unique_ptr<W> widget)
	{
		return AddWidget(std::unique_ptr<Widget>(std::move(widget)));
	}

	template <typename W, typename... Args>
	inline void FilledContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args &&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
	}
}

#endif
