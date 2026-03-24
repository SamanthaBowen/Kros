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

#ifndef Kros_XrUi_Widgets_Containers_FreeformContainer_hpp
#define Kros_XrUi_Widgets_Containers_FreeformContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>

#include <Kros/Utils/Geometry/Vec.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/Geometry/Box.hpp"

#include "SimpleContainer.hpp"
#include "detail/SizeAllocation.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	//! \brief Container with Widgets that can be placed arbitrarily by the programmer or, optionally, the user.
	class FreeformContainer :
		public SimpleContainer
	{
		public:
			FreeformContainer();
			FreeformContainer(Utils::Text::utf8 name);
			virtual ~FreeformContainer();

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, bool keepPose = false);

			/*!
				\brief Add a widget to this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			template <typename W, typename... Args>
			std::shared_ptr<W> AddWidget(const std::shared_ptr<W> &widget, Args&&... args);

			/*!
				\brief Add a widget to this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			template <typename W, typename... Args>
			void AddWidget(std::unique_ptr<W> &&widget, Args&&... args);

			//! \brief Add a widget to this container without taking ownership of the widget.
			template <typename W, typename... Args>
			const std::unique_ptr<W> &AddWidgetUnowned(const std::unique_ptr<W> &widget, Args&&... args);

			//! \brief Add a widget to this container without taking ownership of the widget.
			template <typename W, typename... Args>
			std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args);

			virtual void RemoveWidget(Widget *widget) override;
			using Container::RemoveWidget;

			Utils::Geometry::Vec3<bool> GetArrangeableDimensions() const;
			void SetArrangeableDimensions(Utils::Geometry::Vec3<bool> arrangeableDimensions);
			void SetArrangeableDimensions(bool x, bool y, bool z);
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			Utils::Geometry::Vec3<bool> mArrangeableDimensions;
			boost::qvm::vec<detail::MaxSizeAllocation, 3> mSizeAllocations;

			void AddWidgetImpl(Widget *widget, bool keepPose);

			virtual void HandleWidgetReleased(Widget *widget) override;

			void UpdateWidgetRules(Widget *widget);
			virtual void UpdateLayoutWidgetConstraints(const Widget *widget) override;
			virtual void UpdateLayoutTotalConstraints() override;
			virtual void UpdateLayoutSizes() override;
			virtual void UpdateLayoutPlacements() override;
			void UpdateLayout();

			void ConstrainWidget(Widget *widget);
			void ConstrictDimensions(Geometry::Box &box) const;
	};

	inline void FreeformContainer::SetArrangeableDimensions(bool x, bool y, bool z)
	{
		SetArrangeableDimensions({ x, y, z });
	}

	inline Widget *FreeformContainer::AddWidget(Widget *widget, bool keepPose)
	{
		AddWidgetImpl(widget, keepPose);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::shared_ptr<W> FreeformContainer::AddWidget(const std::shared_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChild(widget);
	}

	template <typename W, typename... Args>
	inline void FreeformContainer::AddWidget(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		AddChild(std::move(widget));
	}

	template <typename W, typename... Args>
	inline const std::unique_ptr<W> &FreeformContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::unique_ptr<W> &&FreeformContainer::AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChildUnowned(std::move(widget));
	}
}

#endif
