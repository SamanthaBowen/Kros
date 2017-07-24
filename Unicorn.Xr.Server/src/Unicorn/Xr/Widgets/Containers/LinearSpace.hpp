#ifndef Unicorn_Xr_Widgets_Containers_LinearSpace_hpp
#define Unicorn_Xr_Widgets_Containers_LinearSpace_hpp

#include <unordered_map>
#include <vector>

#include "Container2.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class LinearSpace :
		public Container2
	{
		public:
			LinearSpace(const Utils::Text::utf8 &name, Flow::ContentDirection direction = Flow::ContentDirection::NextLine);
			LinearSpace(Flow::ContentDirection direction = Flow::ContentDirection::NextLine);

			void AddWidget(const std::shared_ptr<Widget> &widget);
			void AddWidget(const std::shared_ptr<Widget> &widget, size_t index);
			void RemoveWidget(const std::shared_ptr<Widget> &widget);
			void RemoveWidget(size_t index);

			std::shared_ptr<Widget> GetWidgetByIndex(size_t index) const;
			size_t GetIndexOfWidget(const std::shared_ptr<Widget> &widget) const;
			void SetIndexOfWidget(const std::shared_ptr<Widget> &widget, size_t index);

			Flow::ContentDirection GetDirection() const;
			void SetDirection(Flow::ContentDirection direction);
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
		private:
			std::unordered_map<std::shared_ptr<Widget>, size_t> mIndexesByWidget;

			// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
			std::vector<std::shared_ptr<Widget>> mWidgetsIndexed;

			Flow::ContentDirection mDirection;

			virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const override;
			virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;

			virtual void HandleCompartmentMoved(const std::shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose) override;
			virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;

			void UpdateLayout();
			void UpdatePlacement();
	};
}
}
}
}

#endif
