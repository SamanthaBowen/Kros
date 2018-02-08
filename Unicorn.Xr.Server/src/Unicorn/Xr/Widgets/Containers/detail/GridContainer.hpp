#ifndef Unicorn_Xr_Widgets_Containers_detail_GridContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Hash/hasher.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Flow/ContentLinearPosition.hpp"
#include "Unicorn/Xr/Geometry/Box.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class Compartment;
	class Widget;

	namespace Containers
	{
	namespace detail
	{
		template <typename BaseContainer>
		class GridContainer :
			public BaseContainer
		{
			public:
				GridContainer(const Utils::Text::utf8 &name);
				virtual ~GridContainer();

				Flow::ContentAlignment GetGravity() const;
				void SetGravity(Flow::ContentAlignment gravity);

				void RemoveWidget(std::shared_ptr<Widget> widget);
			protected:
				struct Placement
				{
					std::array<size_t, 3> Index;
					std::array<size_t, 3> Span;
				};

				void AddWidget(const std::shared_ptr<Widget> &widget, const Placement &placement, Flow::ContentAlignment alignment);

				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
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
					double Thickness;
					double ThicknessMin;
					double ThicknessPreferred;

					SliceInfo();
					void ClearThickness();
					void UpdateThickness(double thickness, double thicknessMin, double thicknessPreferred, size_t span);
				};

				std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mInfosByWidget;

				std::unordered_map
				<
					std::array<size_t, 3>,
					std::shared_ptr<Widget>,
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

				virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;

				virtual void HandleCompartmentMoved(const std::shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose) override;
				virtual void HandleCompartmentResized(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;

				void SetWidgetPlacement(const std::shared_ptr<Widget> &widget, const Placement &placement, bool updateLayout = true);
				void RemoveWidgetImpl(std::shared_ptr<Widget> widget, bool updateLayout);

				void UpdateSlices();
				void UpdateExistingSlices();
				void UpdatePlacement();
		};
	}
	}
}
}
}

#endif
