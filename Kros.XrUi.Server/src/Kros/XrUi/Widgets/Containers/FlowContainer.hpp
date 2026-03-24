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

#ifndef Kros_XrUi_Widgets_Containers_FlowContainer_hpp
#define Kros_XrUi_Widgets_Containers_FlowContainer_hpp

#include "Kros/XrUi/Styling/FlowSpec.hpp"
#include "Kros/XrUi/Styling/GravitySpec.hpp"

#include "Container.hpp"
#include "detail/SizeAllocation.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	//! \brief Container that lays out its %Widgets along the effective Flow.
	class FlowContainer :
		public Container
	{
		public:
			FlowContainer
			(
				Utils::Text::utf8 name,
				Styling::GravitySpec gravity = Styling::GravitySpec::StartBack
			);

			FlowContainer
			(
				Styling::GravitySpec gravity = Styling::GravitySpec::StartBack
			);

			virtual ~FlowContainer();

			Styling::GravitySpec GetSpecifiedGravity() const;
			void SetSpecifiedGravity(Styling::GravitySpec gravity);
			Styling::Gravity GetEffectiveGravity() const;

			/*!
				\brief Add a widget to the end of this container.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget);

			/*!
				\brief Add a widget to this container at an index.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, size_t index);

			/*!
				\brief Add a widget to the end of this container.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, const Styling::GravitySpec &gravity);

			/*!
				\brief Add a widget to this container at an index.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, size_t index, const Styling::GravitySpec &gravity);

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

			void SetWidgetSpecifiedGravity(Widget *widget, const Styling::GravitySpec &gravity);
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			struct WidgetInfo
			{
				size_t Index;
				Styling::GravitySpec Gravity;
				// TODO: boost::qvm::vec<Geometry::Length, 3> ReleasedSize;

				explicit WidgetInfo
				(
					size_t index,
					const Styling::GravitySpec &gravity
				);
			};

			std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;

			// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
			std::vector<Widget*> mWidgetsIndexed;

			Styling::GravitySpec mGravitySpecified;

			boost::qvm::vec<detail::MaxSizeAllocation, 3> mSizeAllocations;

			void AddWidgetImpl(Widget *widget, const Styling::GravitySpec &gravity);
			void AddWidgetImpl(Widget *widget, size_t index, const Styling::GravitySpec &gravity);

			virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints) override;
			
			virtual void HandleArrangementSemiresolvedSizeChanged
			(
				Widget *widget,
				const Styling::SizeSemiresolved &oldSemiresolvedSize, const Styling::SizeSemiresolved &newSemiresolvedSize
			)
			override;

			virtual void HandleWidgetReleased(Widget *widget) override;

			void InvalidateLayoutConstraints();
			void InvalidateLayoutSizes();
			void InvalidateLayoutPlacements();

			void UpdateLayoutConstraints();
			void UpdateLayoutSizes();
			void UpdateLayoutPlacements();
	};

	inline Widget *FlowContainer::AddWidget(Widget *widget)
	{
		return AddWidget(widget, Styling::GravitySpec::CenterBack);
	}

	inline Widget *FlowContainer::AddWidget(Widget *widget, size_t index)
	{
		return AddWidget(widget, index, Styling::GravitySpec::CenterBack);
	}

	inline Widget *FlowContainer::AddWidget(Widget *widget, const Styling::GravitySpec &gravity)
	{
		AddWidgetImpl(widget, gravity);
		return widget;
	}

	inline Widget *FlowContainer::AddWidget(Widget *widget, size_t index, const Styling::GravitySpec &gravity)
	{
		AddWidgetImpl(widget, index, gravity);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::shared_ptr<W> FlowContainer::AddWidget(const std::shared_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChild(widget);
	}

	template <typename W, typename... Args>
	inline void FlowContainer::AddWidget(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		AddChild(std::move(widget));
	}

	template <typename W, typename... Args>
	inline const std::unique_ptr<W> &FlowContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::unique_ptr<W> &&FlowContainer::AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChildUnowned(std::move(widget));
	}
}

#endif
