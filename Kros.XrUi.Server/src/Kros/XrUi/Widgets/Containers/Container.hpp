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

#ifndef Kros_XrUi_Widgets_Containers_Container_hpp
#define Kros_XrUi_Widgets_Containers_Container_hpp

#include <optional>
#include <unordered_map>

#include <boost/range/adaptor/map.hpp>

#include "Kros/XrUi/Sources/WrapperSource.hpp"
#include "Kros/XrUi/Widgets/Widget.hpp"

namespace Kros::XrUi::Widgets
{
	namespace Containers
	{
		//! \brief Base class of Widget containers with public access.
		class Container :
			public Widget
		{
			friend class Widgets::Widget;

			private:
				struct WidgetInfo
				{
					bool ProgrammerMovable;
					bool UserMovable;
					Styling::StylePseudoTagSwitch<1> StyleUserArrangeableSwitch;
					boost::signals2::scoped_connection WidgetArrangementBoxChangedConnection;
					boost::signals2::scoped_connection WidgetIsDraggedChangedConnection;
					boost::signals2::scoped_connection WidgetArrangementSizeConstraintsChangedConnection;
					boost::signals2::scoped_connection ArrangementSizeSemiresolvedChangedConnection;

					WidgetInfo
					(
						Widget *widget,
						boost::signals2::scoped_connection widgetArrangementBoxChangedConnection,
						boost::signals2::scoped_connection widgetIsDraggedChangedConnection,
						boost::signals2::scoped_connection widgetArrangementSizeConstraintsChangedConnection,
						boost::signals2::scoped_connection arrangementSizeSemiresolvedChangedConnection
					);
				};
			public:
				virtual ~Container();

				/*!
					\brief Gets the set of Widgets added to this Container through Container methods.

					Gets the set of Widgets added to this Container through Container methods. This set is always a subset of
					the Entity.Children, and usually a proper subset since some children serve as visual decoration not to be
					accessible from this set.

					\return Whether the user can rearrange the layout of the Widgets.
				*/
				auto GetWidgets() -> decltype(std::declval<std::unordered_map<Widget*, WidgetInfo>>() | boost::adaptors::map_keys);
				size_t GetWidgetCount();
				bool ContainsWidget(Widget *widget);
				virtual void RemoveWidget(Widget *widget) = 0;
				void RemoveWidget(const std::shared_ptr<Widget> &widget);

				void RemoveAllWidgets();

				/*!
					\brief Get whether the user can rearrange the layout of the Widgets.

					\return Whether the user can rearrange the layout of the Widgets.
				*/
				bool GetAllowUserArrangement() const;

				/*!
					\brief Sets whether the user can rearrange the layout of the Widgets.

					Sets whether the user can rearrange the layout of the Widgets, within the constraints of this container
					type.
				*/
				void SetAllowUserArrangement(bool allowUserArrangement);

				boost::qvm::vec<Geometry::Length, 3> GetArrangementSize(const Widget *widget) const;
			protected:
				Container(Utils::Text::utf8 name);
				
				//virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				//virtual void HandleThemeChanged() override;

				Geometry::Box GetArrangementBox(Widget *widget) const;
				Pose GetArrangementPose(Widget *widget) const;
				//boost::qvm::vec<Geometry::Length, 3> GetArrangementSize(Widget *widget, const boost::qvm::vec<Geometry::Length, 3> &hypotheticalSize) const;
				
				using Widget::SetArrangementBox;

				void SetArrangementBox
				(
					Widget *widget,
					const boost::qvm::vec<Geometry::Length, 3> &position, const boost::qvm::vec<Geometry::Length, 3> &size
				);

				void SetArrangementPose(Widget *widget, const Pose &pose);

				/*
				void SetArrangementSize
				(
					Widget *widget,
					std::optional<Geometry::Length> width, std::optional<Geometry::Length> height, std::optional<Geometry::Length> depth
				);
				*/

				void AddWidgetInternal(Widget *widget);
				void RemoveWidgetInternal(Widget *widget);

				// TODO: Document that these overloads simply call the raw version and then the smart variant of AddChild.
				void AddWidgetInternal(const std::shared_ptr<Widget> &widget);
				void RemoveWidgetInternal(const std::shared_ptr<Widget> &widget);

				void SetWidgetProgrammerMovable(Widget *widget, bool programmerMovable);
				void SetWidgetUserMovable(Widget *widget, bool userMovable);
			private:
				std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>> CreateDefaultDefaultPaddingSource();
				std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>> CreateDefaultDefaultMarginSource();

				std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;
				bool mAllowUserArrangement;

				boost::signals2::signal<void (Widget *)> mWidgetAdded;
				boost::signals2::signal<void (Widget *)> mWidgetRemoved;

				bool GetWidgetProgrammerMovable(Widget *widget) const;
				bool GetWidgetUserMovable(Widget *widget) const;
				void UpdateBoxing(Widget *widget);

				virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) {}
				virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangmentSizeConstraints) {}

				virtual void HandleArrangementSemiresolvedSizeChanged
				(
					Widget *widget,
					const Styling::SizeSemiresolved &oldSemiresolvedSize, const Styling::SizeSemiresolved &newSemiresolvedSize
				)
				{}

				virtual void HandleWidgetGrabbed(Widget *widget) {}
				virtual void HandleWidgetReleased(Widget *widget) {}

				void OnWidgetArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints);
				
				void OnArrangementSemiresolvedSizeChanged
				(
					Widget *widget,
					const Styling::SizeSemiresolved &oldSemiresolvedSize, const Styling::SizeSemiresolved &newSemiresolvedSize
				);

				void OnWidgetIsBeingDraggedChanged(Widget *widget, bool grabbed);
		};
		
		inline void Container::RemoveWidget(const std::shared_ptr<Widget> &widget)
		{
			RemoveWidget(widget.get());
		}
	}
}

#endif
