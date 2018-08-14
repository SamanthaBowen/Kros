#ifndef Unicorn_Xr_Widgets_Containers_Container_hpp
#define Unicorn_Xr_Widgets_Containers_Container_hpp

#include <optional>
#include <unordered_map>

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
		/*!
			\brief Base class of Widget containers with public access.
		*/
		class Container :
			public Widget
		{
			friend class Widgets::Widget;

			private:
				struct WidgetInfo
				{
					std::shared_ptr<Compartment> Compartment;
					bool ProgrammerMovable;
					boost::qvm::vec<bool, 3> ProgrammerResizableDimensions;
					bool UserMovable;
					boost::qvm::vec<bool, 3> UserResizableDimensions;
					boost::signals2::scoped_connection CompartmentPoseChangedConnection;
					boost::signals2::scoped_connection CompartmentSizeChangedConnection;
					boost::signals2::scoped_connection CompartmentGrabbedChangedConnection;
					boost::signals2::scoped_connection CompartmentSizeSpecsChangedConnection;
					boost::signals2::scoped_connection IsAutoSizedChangedConnection;

					WidgetInfo
					(
						const std::shared_ptr<class Compartment> &compartment,
						boost::signals2::scoped_connection compartmentPoseChangedConnection,
						boost::signals2::scoped_connection compartmentSizeChangedConnection,
						boost::signals2::scoped_connection compartmentGrabbedChangedConnection,
						boost::signals2::scoped_connection compartmentSizeSpecsChangedConnection,
						boost::signals2::scoped_connection isAutoSizedChangedConnection
					);
				};
			public:
				Container(const Utils::Text::utf8 &name);

				/*!
					\brief Gets the set of Widgets added to this Container through Container methods.

					Gets the set of Widgets added to this Container through Container methods. This set is always a subset of
					the Entity.Children, and usually a proper subset since some children serve as visual decoration not to be
					accessible from this set.

					\return Whether the user can rearrange the layout of the Widgets.
				*/
				auto GetWidgets() -> decltype(std::declval<std::unordered_map<std::shared_ptr<Widget>, WidgetInfo>>() | boost::adaptors::map_keys);
				bool ContainsWidget(const std::shared_ptr<Widget> &widget);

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

				boost::qvm::vec<double, 3> GetArrangementSize(const std::shared_ptr<Widget> &widget) const;
			protected:
				//virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				//virtual void HandleThemeChanged() override;

				std::shared_ptr<Compartment> GetCompartment(const std::shared_ptr<Widget> &widget);
				Geometry::Box GetArrangementBox(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<Geometry::Length, 3> GetMinimumArrangementSize(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<Geometry::Length, 3> GetPreferredArrangementSize(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<Geometry::Length, 3> GetMaximumArrangementSize(const std::shared_ptr<Widget> &widget) const;

				void SetArrangementBox(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);

				void SetArrangementBox
				(
					const std::shared_ptr<Widget> &widget,
					const boost::qvm::vec<Geometry::Length, 3> &position, const boost::qvm::vec<Geometry::Length, 3> &size
				);

				void SetArrangementPose(const std::shared_ptr<Widget> &widget, const Pose &pose);
				void SetArrangementSize(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<Geometry::Length, 3> &size);

				void SetArrangementSize
				(
					const std::shared_ptr<Widget> &widget,
					std::optional<Geometry::Length> width, std::optional<Geometry::Length> height, std::optional<Geometry::Length> depth
				);

				void AddWidgetInternal(const std::shared_ptr<Widget> &widget);
				void RemoveWidgetInternal(const std::shared_ptr<Widget> &widget);

				void SetWidgetProgrammerMovable(const std::shared_ptr<Widget> &widget, bool programmerMovable);
				void SetWidgetProgrammerResizableDimensions(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<bool, 3> &programmerResiszableDimensions);
				void SetWidgetProgrammerResizableDimensions(const std::shared_ptr<Widget> &widget, bool x, bool y, bool z);
				void SetWidgetUserMovable(const std::shared_ptr<Widget> &widget, bool userMovable);
				void SetWidgetUserResizableDimensions(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<bool, 3> &userResiszableDimensions);
				void SetWidgetUserResizableDimensions(const std::shared_ptr<Widget> &widget, bool x, bool y, bool z);
			private:
				std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mWidgetInfos;
				bool mAllowUserArrangement;

				boost::signals2::signal<void (const std::shared_ptr<Widget> &)> mWidgetAdded;
				boost::signals2::signal<void (const std::shared_ptr<Widget> &)> mWidgetRemoved;

				bool GetWidgetProgrammerMovable(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<bool, 3> GetWidgetProgrammerResizableDimensions(const std::shared_ptr<Widget> &widget) const;
				bool GetWidgetUserMovable(const std::shared_ptr<Widget> &widget) const;
				boost::qvm::vec<bool, 3> GetWidgetUserResizableDimensions(const std::shared_ptr<Widget> &widget) const;

				virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const = 0;
				void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment);

				virtual void HandleWidgetSizeSpecsChanged(const std::shared_ptr<Widget> &widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangmentSizeSpecs) {}
				virtual void HandleWidgetIsAutoSizedChanged(const std::shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized) {}
				virtual void HandleWidgetMovedOrResized(const std::shared_ptr<Widget> &widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) {}
				virtual void HandleWidgetGrabbed(const std::shared_ptr<Widget> &widget) {}
				virtual void HandleWidgetReleased(const std::shared_ptr<Widget> &widget) {}

				void OnCompartmentMoved(const std::shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose);
				void OnCompartmentResized(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize);
				void OnCompartmentSizeSpecsChanged(const std::shared_ptr<Widget> &widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs);
				void OnCompartmentIsAutoSizedChanged(const std::shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized);
				void OnCompartmentGrabbedChanged(const std::shared_ptr<Widget> &widget, bool grabbed);
		};

		inline void Container::SetWidgetProgrammerResizableDimensions(const std::shared_ptr<Widget> &widget, bool x, bool y, bool z)
		{
			SetWidgetProgrammerResizableDimensions(widget, {x, y, z});
		}

		inline void Container::SetWidgetUserResizableDimensions(const std::shared_ptr<Widget> &widget, bool x, bool y, bool z)
		{
			SetWidgetUserResizableDimensions(widget, {x, y, z});
		}
	}
}
}
}

#endif
