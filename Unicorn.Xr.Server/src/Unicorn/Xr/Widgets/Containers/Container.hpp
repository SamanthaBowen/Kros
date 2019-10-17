#ifndef Unicorn_Xr_Widgets_Containers_Container_hpp
#define Unicorn_Xr_Widgets_Containers_Container_hpp

#include <optional>
#include <unordered_map>

#include <boost/range/adaptor/map.hpp>

#include "Unicorn/Xr/Sources/WrapperSource.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr::Widgets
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
			friend class Widgets::Compartment;

			private:
				struct WidgetInfo
				{
					std::unique_ptr<Compartment> Compartment;
					bool ProgrammerMovable;
					boost::qvm::vec<bool, 3> ProgrammerResizableDimensions;
					bool UserMovable;
					boost::qvm::vec<bool, 3> UserResizableDimensions;
					Styling::StylePsuedoTagSwitch<1> StyleUserArrangeableSwitch;
					boost::signals2::scoped_connection CompartmentPoseChangedConnection;
					boost::signals2::scoped_connection CompartmentSizeChangedConnection;
					boost::signals2::scoped_connection CompartmentGrabbedChangedConnection;
					boost::signals2::scoped_connection CompartmentSizeConstraintsChangedConnection;
					boost::signals2::scoped_connection IsAutoSizedChangedConnection;

					WidgetInfo
					(
						std::unique_ptr<class Compartment> &&compartment,
						boost::signals2::scoped_connection compartmentPoseChangedConnection,
						boost::signals2::scoped_connection compartmentSizeChangedConnection,
						boost::signals2::scoped_connection compartmentGrabbedChangedConnection,
						boost::signals2::scoped_connection compartmentSizeConstraintsChangedConnection,
						boost::signals2::scoped_connection isAutoSizedChangedConnection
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
				bool ContainsWidget(Widget *widget);
				virtual void RemoveWidget(Widget *widget) = 0;
				void RemoveWidget(const std::shared_ptr<Widget> &widget);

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

				Layout::BoxThicknessSpec GetDefaultMargin() const;
				void SetDefaultMargin(const Layout::BoxThicknessSpec &defaultMargin);
				
				template <typename Handler>
				boost::signals2::connection AddDefaultMarginChangedHandler(Handler &&handler);
				
				// TODO: Get Set Reset DefaultMarginSource
				
				Layout::BoxThicknessSpec GetDefaultPadding() const;
				void SetDefaultPadding(const Layout::BoxThicknessSpec &defaultPadding);
				
				template <typename Handler>
				boost::signals2::connection AddDefaultPaddingChangedHandler(Handler &&handler);
				
				// TODO: Get Set Reset DefaultPaddingSource
				
				Layout::BoxThicknessSpec GetDefaultFramePadding() const;
				// TODO: SetDefaultFramePadding
				
				template <typename Handler>
				boost::signals2::connection AddDefaultFramePaddingChangedHandler(Handler &&handler);
				
				// TODO: Get, Set, virtual=0 Reset DefaultFramePaddingSource

				boost::qvm::vec<Geometry::Length, 3> GetArrangementSize(Widget *widget) const;
			protected:
				Container(Utils::Text::utf8 name);
				
				//virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				//virtual void HandleThemeChanged() override;

				Compartment *GetCompartment(Widget *widget);
				Geometry::Box GetArrangementBox(Widget *widget) const;
				boost::qvm::vec<Geometry::Length, 3> GetArrangementSize(Widget *widget, const boost::qvm::vec<Geometry::Length, 3> &hypotheticalSize) const;
				
				boost::qvm::vec<Geometry::Length, 3> GetMinimumArrangementSize(Widget *widget) const;
				boost::qvm::vec<Geometry::Length, 3> GetPreferredArrangementSize(Widget *widget) const;
				boost::qvm::vec<Geometry::Length, 3> GetMaximumArrangementSize(Widget *widget) const;

				void SetArrangementBox(Widget *widget, const Geometry::Box &box);

				void SetArrangementBox
				(
					Widget *widget,
					const boost::qvm::vec<Geometry::Length, 3> &position, const boost::qvm::vec<Geometry::Length, 3> &size
				);

				void SetArrangementPose(Widget *widget, const Pose &pose);
				void SetArrangementSize(Widget *widget, const boost::qvm::vec<Geometry::Length, 3> &size);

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
				void SetWidgetProgrammerResizableDimensions(Widget *widget, const boost::qvm::vec<bool, 3> &programmerResiszableDimensions);
				void SetWidgetProgrammerResizableDimensions(Widget *widget, bool x, bool y, bool z);
				void SetWidgetUserMovable(Widget *widget, bool userMovable);
				void SetWidgetUserResizableDimensions(Widget *widget, const boost::qvm::vec<bool, 3> &userResiszableDimensions);
				void SetWidgetUserResizableDimensions(Widget *widget, bool x, bool y, bool z);
			private:
				std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>> CreateDefaultDefaultPaddingSource();
				std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>> CreateDefaultDefaultMarginSource();

				std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;
				bool mAllowUserArrangement;

				std::shared_ptr<Sources::WrapperSource<Layout::BoxThicknessSpec>>
				mDefaultPaddingSource;
				std::shared_ptr<Sources::WrapperSource<Layout::BoxThicknessSpec>>
				mDefaultMarginSource;
			
			// TODO: Change back to private.
			protected:
				std::shared_ptr<Sources::WrapperSource<Layout::BoxThicknessSpec>>
				mDefaultFramePaddingSource;
			private:

				boost::signals2::signal<void (Widget *)> mWidgetAdded;
				boost::signals2::signal<void (Widget *)> mWidgetRemoved;

				bool GetWidgetProgrammerMovable(Widget *widget) const;
				boost::qvm::vec<bool, 3> GetWidgetProgrammerResizableDimensions(Widget *widget) const;
				bool GetWidgetUserMovable(Widget *widget) const;
				boost::qvm::vec<bool, 3> GetWidgetUserResizableDimensions(Widget *widget) const;

				std::unique_ptr<Compartment> CreateCompartment(Widget *widget);
				void UpdateCompartment(Widget *widget, Compartment *compartment);

				virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) {}
				virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangmentSizeConstraints) {}
				virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) {}
				
				virtual void HandleWidgetGrabbed(Widget *widget) {}
				virtual void HandleWidgetReleased(Widget *widget) {}

				void OnCompartmentMoved(Widget *widget, const Pose &oldPose, const Pose &newPose);
				void OnCompartmentResized(Widget *widget, const Geometry::Size &oldSize, const Geometry::Size &newSize);
				void OnCompartmentSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints);
				void OnCompartmentIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized);
				void OnCompartmentGrabbedChanged(Widget *widget, bool grabbed);
		};
		
		template <typename Handler>
		inline boost::signals2::connection Container::AddDefaultMarginChangedHandler(Handler &&handler)
		{
			return mDefaultMarginSource->AddValueChangedHandler(std::forward<Handler>(handler));
		}
		
		template <typename Handler>
		inline boost::signals2::connection Container::AddDefaultPaddingChangedHandler(Handler &&handler)
		{
			return mDefaultPaddingSource->AddValueChangedHandler(std::forward<Handler>(handler));
		}
		
		template <typename Handler>
		inline boost::signals2::connection Container::AddDefaultFramePaddingChangedHandler(Handler &&handler)
		{
			return mDefaultFramePaddingSource->AddValueChangedHandler(std::forward<Handler>(handler));
		}
		
		inline void Container::RemoveWidget(const std::shared_ptr<Widget> &widget)
		{
			RemoveWidget(widget.get());
		}

		inline void Container::SetWidgetProgrammerResizableDimensions(Widget *widget, bool x, bool y, bool z)
		{
			SetWidgetProgrammerResizableDimensions(widget, {x, y, z});
		}

		inline void Container::SetWidgetUserResizableDimensions(Widget *widget, bool x, bool y, bool z)
		{
			SetWidgetUserResizableDimensions(widget, {x, y, z});
		}
	}
}

#include "Unicorn/Xr/Widgets/Compartment.hpp"

#endif
