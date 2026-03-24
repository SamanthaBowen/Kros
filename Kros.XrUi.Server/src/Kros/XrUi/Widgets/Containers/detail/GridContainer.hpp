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

#ifndef Kros_XrUi_Widgets_Containers_detail_GridContainer_hpp
#define Kros_XrUi_Widgets_Containers_detail_GridContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Collections/dynamic_array.hpp>
#include <Kros/Utils/Hash/hasher.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/Geometry/Box.hpp"
#include "Kros/XrUi/Layout/Alignment.hpp"
#include "Kros/XrUi/Styling/AxisSpec.hpp"

#include "../SimpleContainer.hpp"
#include "SizeAllocation.hpp"

namespace Kros::XrUi::Widgets::Containers::detail
{
	/*
		TODO: Container Behavior
			Flow Changed:					?
			Resize:							?
			Widget Add/Remove:				?
			Widget Size Specs Changed:		?
			Widget Grabbed Move/Resize:		?
			Widget Ungrabbed Move/Resize:	?
			Widget Released:				?
	*/

	class GridContainer :
		public SimpleContainer
	{
		public:
			GridContainer(Utils::Text::utf8 name);
			virtual ~GridContainer();

			Layout::Alignment GetGravity() const;
			void SetGravity(Layout::Alignment gravity);

			virtual void RemoveWidget(Widget *widget) override;
			using Container::RemoveWidget;
		protected:
			enum class Axis :
				uint8_t
			{
				Primary		= uint8_t(Layout::Axis::LogicalPrimary),
				Secondary	= uint8_t(Layout::Axis::LogicalSecondary),
				Tertiary	= uint8_t(Layout::Axis::LogicalTertiary),
			};

			struct Placement
			{
				std::array<size_t, 3> Index;
				std::array<size_t, 3> Span;
			};

			Widget *GetWidget(const std::array<size_t, 3> &index);

			void AddWidgetImpl(Widget *widget, const Placement &placement, Layout::Alignment alignment);

			void InsertGap(Axis axis, ssize_t i);
			void InsertGap(Axis axis0, size_t i0, Axis a1, ssize_t i1);
			void InsertGap(Axis axis0, size_t i0, Axis a1, size_t i1, Axis axis2, ssize_t i2);
			void RemoveSlice(Axis axis, size_t i);
			void RemoveAisle(Axis sliceAxis, size_t sliceI, Axis aisleAxis, size_t aisleI);
			void RemoveCell(Axis sliceAxis, size_t sliceI, Axis aisleAxis, size_t aisleI, Axis cellAxis, size_t cellI);

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			struct WidgetInfo
			{
				Placement Placement;
				Layout::Alignment Alignment;

				explicit WidgetInfo(const struct Placement &placement, const Layout::Alignment &alignment);
			};

			struct SliceInfo
			{
				Geometry::Length Thickness;
				Geometry::Length ThicknessMin;
				Geometry::Length ThicknessPreferred;
				detail::MaxSizeAllocation SizeAllocation;

				SliceInfo();
				void ResetConstraints();
				void AccumulateConstraints
				(
					Styling::Axis axis,
					const Widget *widget,
					size_t span
				);

				void ResetSize();
				void AccumulateSize
				(
					Geometry::Length thickness,
					size_t span
				);
			};

			std::unordered_map<const Widget *, WidgetInfo> mInfosByWidget;

			std::unordered_map
			<
				std::array<size_t, 3>,
				Widget*,
				Utils::hasher<std::array<size_t, 3>>
			> mWidgetsIndexed;

			std::vector<SliceInfo> mSlicesPrimary;
			std::vector<SliceInfo> mSlicesSecondary;
			std::vector<SliceInfo> mSlicesTertiary;

			Layout::Alignment mGravity;

			bool mSlicesInvalidated;
			bool mSliceSizesInvalidated;

			virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleWidgetReleased(Widget *widget) override;

			void SetWidgetPlacement(Widget *widget, const Placement &placement, bool updateLayout = true);
			void RemoveWidgetImpl(Widget *widget, bool updateLayout);

			void InvalidateSlices();
			void InvalidateSliceSizes();

			void UpdateSlices();
			void UpdateLayoutPlacements();

			void UpdateWidgetRules(Widget *widget);
			virtual void UpdateLayoutWidgetConstraints(const Widget *widget) override;
			void UpdateSliceLayoutConstraints(Styling::LogicalAxis axis, size_t sliceIndex);
			virtual void UpdateLayoutTotalConstraints() override;
			void UpdateLayoutSizes();
	};
}

#endif
