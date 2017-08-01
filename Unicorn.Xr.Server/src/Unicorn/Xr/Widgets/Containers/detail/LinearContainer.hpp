#ifndef Unicorn_Xr_Widgets_Containers_detail_LinearContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_LinearContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>
#include <boost/qvm/vec.hpp>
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
		class LinearContainer :
			public BaseContainer
		{
			public:
				LinearContainer(const Utils::Text::utf8 &name, Flow::ContentDirection direction = Flow::ContentDirection::NextLine);
				virtual ~LinearContainer();

				bool GetIsAutoSizedArea() const;
				void SetIsAutoSizedArea(bool isAutoSizedArea);

				void AddWidget(const std::shared_ptr<Widget> &widget, bool expand = false);
				void AddWidget(const std::shared_ptr<Widget> &widget, const Flow::ContentAlignment &alignment, bool expand = false);
				void AddWidget(const std::shared_ptr<Widget> &widget, size_t index, const Flow::ContentAlignment &alignment, bool expand = false);
				void RemoveWidget(const std::shared_ptr<Widget> &widget);
				void RemoveWidget(size_t index);

				std::shared_ptr<Widget> GetWidgetByIndex(size_t index) const;
				size_t GetIndexOfWidget(const std::shared_ptr<Widget> &widget) const;
				void SetIndexOfWidget(const std::shared_ptr<Widget> &widget, size_t index);
				void SetWidgetExpand(const std::shared_ptr<Widget> &widget, bool expand);
				void SetWidgetAlignment(const std::shared_ptr<Widget> &widget, const Flow::ContentAlignment &alignment);

				Flow::ContentDirection GetDirection() const;
				void SetDirection(Flow::ContentDirection direction);
				Flow::ContentLinearPosition GetGravity() const;
				void SetGravity(Flow::ContentLinearPosition gravity);
			protected:
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			private:
				struct WidgetInfo
				{
					size_t Index;
					Flow::ContentAlignment Alignment;
					bool Expand;

					explicit WidgetInfo(size_t index, const Flow::ContentAlignment &alignment, bool expand);
				};

				bool mIsAutoSizedArea;

				std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mInfosByWidget;

				// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
				std::vector<std::shared_ptr<Widget>> mWidgetsIndexed;

				Flow::ContentDirection mDirection;
				Flow::ContentLinearPosition mGravity;

				virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;

				virtual void HandleCompartmentMoved(const std::shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose) override;
				virtual void HandleCompartmentResized(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;

				void UpdateLayout();
				void UpdatePlacement();
				void UpdateAutoSizing();
		};
	}
	}
}
}
}

#endif
