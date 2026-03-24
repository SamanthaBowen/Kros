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

#ifndef Kros_XrUi_Widgets_Containers_LinearContainer_hpp
#define Kros_XrUi_Widgets_Containers_LinearContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/Geometry/Box.hpp"
#include "Kros/XrUi/Layout/Alignment.hpp"
#include "Kros/XrUi/Layout/LinearAlignment.hpp"

#include "Kros/XrUi/Styling/DirectionSpec.hpp"
#include "Kros/XrUi/Styling/Gravity.hpp"

#include "SimpleContainer.hpp"
#include "detail/SizeAllocation.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	namespace detail
	{
		class DefaultFramePaddingSource;
	}
	
	//! \brief A linear container where the Widgets are arranged in a line.
	class LinearContainer :
		public SimpleContainer
	{
		public:
			LinearContainer
			(
				Utils::Text::utf8 name,
				Styling::DirectionSpec direction = Styling::DirectionSpec::NextLine,
				Styling::LinearGravitySpec gravity = Styling::LinearGravitySpec::Start
			);

			LinearContainer
			(
				Styling::DirectionSpec direction = Styling::DirectionSpec::NextLine,
				Styling::LinearGravitySpec gravity = Styling::LinearGravitySpec::Start
			);

			LinearContainer(Styling::LinearGravitySpec gravity);

			virtual ~LinearContainer();

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, size_t index);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, const Layout::Alignment &alignment);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, size_t index, const Layout::Alignment &alignment);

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
			void RemoveWidget(size_t index);
			using Container::RemoveWidget;

			Widget *GetWidgetByIndex(size_t index) const;

			size_t GetIndexOfWidget(Widget *widget) const;
			void SetIndexOfWidget(Widget *widget, size_t index);

			void SetWidgetAlignment(Widget *widget, const Layout::Alignment &alignment);

			Styling::DirectionSpec GetSpecifiedDirection() const;
			void SetSpecifiedDirection(Styling::DirectionSpec direction);
			Styling::Direction GetEffectiveDirection() const;
			
			template <typename Handler>
			boost::signals2::connection AddEffectiveDirectionChangedHandler(Handler &&handler) { return mDirectionEffectiveChanged.connect(std::forward<Handler>(handler)); }
			
			Styling::LinearGravitySpec GetSpecifiedGravity() const;
			void SetSpecifiedGravity(Styling::LinearGravitySpec gravity);
			Styling::LinearGravity GetEffectiveGravity() const;
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			struct WidgetInfo
			{
				size_t Index;
				Layout::Alignment Alignment;
				boost::qvm::vec<Geometry::Length, 3> ReleasedSize;

				explicit WidgetInfo
				(
					size_t index,
					const Layout::Alignment &alignment
				);
			};
			
			std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>> CreateDefaultDefaultFramePaddingSource();

			std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;

			// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
			std::vector<Widget*> mWidgetsIndexed;

			boost::signals2::signal<void (Styling::Direction oldDirection, Styling::Direction newDirection)> mDirectionEffectiveChanged;
			
			Styling::DirectionSpec mDirectionSpecified;
			Styling::LinearGravitySpec mGravitySpecified;
			Styling::StylePseudoTagSwitch<2> mStyleDirectionSwitch;

			detail::TotalSizeAllocation mSizeAllocationAlong;
			detail::MaxSizeAllocation mSizeAllocationAcross;
			detail::MaxSizeAllocation mSizeAllocationDepth;

			void AddWidgetImpl(Widget *widget, const Layout::Alignment &alignment);
			void AddWidgetImpl(Widget *widget, size_t index, const Layout::Alignment &alignment);
			void AddWidgetImpl(Widget *widget);
			void AddWidgetImpl(Widget *widget, size_t index);

			virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleWidgetReleased(Widget *widget) override;

			void UpdateWidgetRules(Widget *widget);
			virtual void UpdateLayoutWidgetConstraints(const Widget *widget) override;
			virtual void UpdateLayoutTotalConstraints() override;
			virtual void UpdateLayoutSizes() override;
			virtual void UpdateLayoutPlacements() override;

			void OnEffectiveDirectionChanged(Styling::Direction oldDirection, Styling::Direction newDirection);
			void UpdateEffectiveDirection();
			void UpdateWidgetReleasedSize(Widget *widget, const Geometry::Size &widgetSize);
	};

	inline Widget *LinearContainer::AddWidget(Widget *widget)
	{
		return AddWidget(widget, Layout::Alignment::CenterBack);
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, size_t index)
	{
		return AddWidget(widget, index, Layout::Alignment::CenterBack);
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, const Layout::Alignment &alignment)
	{
		AddWidgetImpl(widget, alignment);
		return widget;
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, size_t index, const Layout::Alignment &alignment)
	{
		AddWidgetImpl(widget, index, alignment);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::shared_ptr<W> LinearContainer::AddWidget(const std::shared_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChild(widget);
	}

	template <typename W, typename... Args>
	inline void LinearContainer::AddWidget(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		AddChild(std::move(widget));
	}

	template <typename W, typename... Args>
	inline const std::unique_ptr<W> &LinearContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::unique_ptr<W> &&LinearContainer::AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChildUnowned(std::move(widget));
	}
}

#endif
