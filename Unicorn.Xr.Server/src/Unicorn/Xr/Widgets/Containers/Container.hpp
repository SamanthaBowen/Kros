#ifndef Unicorn_Xr_Widgets_Containers_Container_hpp
#define Unicorn_Xr_Widgets_Containers_Container_hpp

#include <unordered_map>
#include <boost/optional/optional.hpp>
#include <boost/range/adaptor/map.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class Compartment;

	namespace Containers
	{
		class Container :
			public Widget
		{
			public:
				Container(const Utils::Text::utf8 &name);

				auto GetWidgets() -> decltype(std::declval<std::unordered_map<std::shared_ptr<Widget>, std::shared_ptr<Compartment>>>() | boost::adaptors::map_keys);

				bool GetAllowUserArrangement() const;
				void SetAllowUserArrangement(bool allowUserArrangement);
			protected:
				//virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				//virtual void HandleThemeChanged() override;

				std::shared_ptr<Compartment> GetCompartment(const std::shared_ptr<Widget> &widget);
				Geometry::Box GetArrangementBox(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<double, 3> GetArrangementSize(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<double, 3> GetMinimumArrangementSize(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<double, 3> GetPreferredArrangementSize(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<double, 3> GetMaximumArrangementSize(const std::shared_ptr<Widget> &widget) const;

				void SetArrangementBox(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);
				void SetArrangementSize(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &size);
				void SetArrangementSize(const std::shared_ptr<Widget> &widget, boost::optional<double> width, boost::optional<double> height, boost::optional<double> depth);

				void SetAutoSizing(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<bool, 3> &autoSizing);

				void AddWidgetInternal(const std::shared_ptr<Widget> &widget);
				void RemoveWidgetInternal(const std::shared_ptr<Widget> &widget);
			private:
				std::unordered_map<std::shared_ptr<Widget>, std::shared_ptr<Compartment>> mCompartmentsByWidget;
				bool mAllowUserArrangement;

				boost::signals2::signal<void (const std::shared_ptr<Widget> &)> mWidgetAdded;
				boost::signals2::signal<void (const std::shared_ptr<Widget> &)> mWidgetRemoved;

				virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const = 0;
				virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) = 0;

				virtual void HandleCompartmentMoved(const std::shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose) {}
				virtual void HandleCompartmentResized(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) {}
				virtual void HandleCompartmentGrabbed(const std::shared_ptr<Widget> &widget) {}
				virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) {}

				void OnCompartmentMoved(const std::shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose);
				void OnCompartmentResized(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize);
				void OnCompartmentGrabbedChanged(const std::shared_ptr<Widget> &widget, bool grabbed);
		};
	}
}
}
}

#endif
