#ifndef Unicorn_Xr_Widgets_Containers_detail_GridContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Hash/hasher.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/SizeSpecs.hpp"
#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Flow/ContentLinearPosition.hpp"
#include "Unicorn/Xr/Geometry/Box.hpp"

namespace Unicorn::Xr::Widgets
{
	class Compartment;
	class Widget;

	namespace Containers::detail
	{
		/*
			TODO: Container Behavior
				Flow Changed:					?
				Resize:							?
				Widget Add/Remove:				?
				Widget Size Specs Changed:		?
				Widget Auto Sized Disabled:		?
				Widget Grabbed Move/Resize:		?
				Widget Ungrabbed Move/Resize:	?
				Widget Released:				?
		*/

		template <typename BaseContainer>
		class GridContainer :
			public BaseContainer
		{
			public:
				GridContainer(const Utils::Text::utf8 &name);
				virtual ~GridContainer();

				Flow::ContentAlignment GetGravity() const;
				void SetGravity(Flow::ContentAlignment gravity);

				virtual void RemoveWidget(Widget *widget) override;
				void RemoveWidget(const std::shared_ptr<Widget> &widget);
			protected:
				enum class Axis
				{
					Primary		= char(Flow::ContentAxis::LogicalPrimary),
					Secondary	= char(Flow::ContentAxis::LogicalSecondary),
					Tertiary	= char(Flow::ContentAxis::LogicalTertiary),
				};

				struct Placement
				{
					std::array<size_t, 3> Index;
					std::array<size_t, 3> Span;
				};

				Widget *GetWidget(const std::array<size_t, 3> &index);
				void AddWidget(Widget *widget, const Placement &placement, Flow::ContentAlignment alignment);
				void AddWidget(const std::shared_ptr<Widget> &widget, const Placement &placement, Flow::ContentAlignment alignment);
				void InsertGap(Axis axis, ssize_t i);
				void InsertGap(Axis axis0, size_t i0, Axis a1, ssize_t i1);
				void InsertGap(Axis axis0, size_t i0, Axis a1, size_t i1, Axis axis2, ssize_t i2);
				void RemoveSlice(Axis axis, size_t i);
				void RemoveAisle(Axis sliceAxis, size_t sliceI, Axis aisleAxis, size_t aisleI);
				void RemoveCell(Axis sliceAxis, size_t sliceI, Axis aisleAxis, size_t aisleI, Axis cellAxis, size_t cellI);

				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			private:
				struct WidgetInfo
				{
					Placement Placement;
					Flow::ContentAlignment Alignment;

					explicit WidgetInfo(const struct Placement &placement, const Flow::ContentAlignment &alignment);
				};

				struct SliceInfo
				{
					bool Expand;
					Geometry::Length Thickness;
					Geometry::Length ThicknessMin;
					Geometry::Length ThicknessPreferred;

					SliceInfo();
					void ClearThickness();
					void UpdateThickness
					(
						Geometry::Length thickness,
						Geometry::Length thicknessMin,
						Geometry::Length thicknessPreferred,
						size_t span
					);
				};

				std::unordered_map<Widget*, WidgetInfo> mInfosByWidget;

				std::unordered_map
				<
					std::array<size_t, 3>,
					Widget*,
					Utils::hasher<std::array<size_t, 3>>
				> mWidgetsIndexed;

				std::vector<SliceInfo> mSlicesPrimary;
				std::vector<SliceInfo> mSlicesSecondary;
				std::vector<SliceInfo> mSlicesTertiary;

				Flow::ContentAlignment mGravity;

				// HACK: To prevent reentrance in UpdateSlices, UpdateExistingSlices, and UpdatePlacement.
				bool mAlteringSlices;
				bool mAlteringExistingSlices;
				bool mAlteringPlacement;

				virtual void HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs) override;
				virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
				virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
				virtual void HandleWidgetReleased(Widget *widget) override;

				void SetWidgetPlacement(Widget *widget, const Placement &placement, bool updateLayout = true);
				void RemoveWidgetImpl(Widget *widget, bool updateLayout);

				void UpdateSlices();
				void UpdateExistingSlices();
				void UpdatePlacement();

				void UpdateWidgetRules(Widget *widget);
				void UpdateWidgetSize(Widget *widget);
		};

		template <typename BaseContainer>
		void GridContainer<BaseContainer>::RemoveWidget(const std::shared_ptr<Widget> &widget)
		{
			return RemoveWidget(widget.get());
		}
	}
}

#endif
