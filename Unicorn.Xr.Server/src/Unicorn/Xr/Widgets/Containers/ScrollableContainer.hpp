#ifndef Unicorn_Xr_Widgets_Containers_ScrollableContainer_hpp
#define Unicorn_Xr_Widgets_Containers_ScrollableContainer_hpp

#include <memory>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/detail/Parts/InsideOutCube.hpp"

#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Unicorn/Xr/Gestures/Grab.hpp"
#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"

#include "Unicorn/Xr/Widgets/Features/RangeSlider.hpp"

#include "Container.hpp"

namespace Unicorn::Xr
{
	namespace Sources
	{
		template <typename T>
		class Source;
	}

	namespace Widgets::Containers
	{
		//! \brief Container that only contains one Widget which can be scrolled around if bigger than the container.
		class ScrollableContainer :
			public Container
		{
			// TODO: Prevent setting IsUserArrangable to true.

			public:
				enum class SizeMode
				{
					Preferred,
					Manual
				};

				enum class ScrollBarVisibility
				{
					Never,
					Auto,
					Always
				};

				ScrollableContainer();
				ScrollableContainer(Utils::Text::utf8 name);
				virtual ~ScrollableContainer() = default;

				Widget *GetWidget();

				/*!
					\brief Set a widget for this container.

					Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
				*/
				template <typename W>
				W *SetWidget(W *widget);

				/*!
					\brief Set a widget for this container.

					Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
				*/
				template <typename W>
				W *SetWidget(W *widget, SizeMode sizeMode);

				/*!
					\brief Set a widget for this container.

					Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
				*/
				template <typename W, typename... Args>
				const std::shared_ptr<W> &SetWidget(const std::shared_ptr<W> &widget, Args&&... args);

				/*!
					\brief Set a widget for this container.

					Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
				*/
				template <typename W, typename... Args>
				void SetWidget(std::unique_ptr<W> &&widget, Args&&... args);

				//! \brief Set a widget for this container without taking ownership of the widget.
				template <typename W, typename... Args>
				std::unique_ptr<W> &SetWidgetUnowned(std::unique_ptr<W> &widget, Args&&... args);

				//! \brief Set a widget for this container without taking ownership of the widget.
				template <typename W, typename... Args>
				std::unique_ptr<W> &&SetWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args);

				virtual void RemoveWidget(Widget *widget) override;
				using Container::RemoveWidget;

				SizeMode GetWidgetSizeMode() const;
				void SetWidgetSizeMode(SizeMode sizeMode);

				boost::qvm::vec<Geometry::Length, 3> GetScrollPosition() const;
				void SetScrollPosition(const boost::qvm::vec<Geometry::Length, 3> &scrollPosition);
				boost::qvm::vec<Geometry::Length, 3> GetScrollWindowSize() const;
				boost::qvm::vec<Geometry::Length, 3> GetScrollContentSize() const;
				// TODO: 2d equivilants of these functions, or not?

				template <typename H>
				boost::signals2::connection AddScrollPositionChangedHandler(H &&handler)
				{
					return mScrollPositionChanged.connect(std::forward<H>(handler));
				}

				ScrollBarVisibility GetPrimaryScrollBarVisibility() const;
				void SetPrimaryScrollBarVisibility(ScrollBarVisibility visibility);
				ScrollBarVisibility GetSecondaryScrollBarVisibility() const;
				void SetSecondaryScrollBarVisibility(ScrollBarVisibility visibility);
				ScrollBarVisibility GetTertiaryScrollBarVisibility() const;
				void SetTertiaryScrollBarVisibility(ScrollBarVisibility visibility);

				boost::qvm::vec<bool, 3> GetScrollableDimensions() const;
				void SetScrollableDimensions(boost::qvm::vec<bool, 3> resizableDimensions);
			protected:
				virtual void HandleThemeChanged() override;
			private:
				struct WidgetInfo
				{
					SizeMode SizeMode;

					WidgetInfo();
					explicit WidgetInfo(enum SizeMode sizeMode);
				};

				struct GrabInfo
				{
					std::shared_ptr<Gestures::RelativeGrab> Relative;
					boost::signals2::scoped_connection PoseChangedConnection;

					GrabInfo(const std::shared_ptr<Gestures::RelativeGrab> &relative, boost::signals2::connection &&poseChangedConnection) :
						Relative(relative),
						PoseChangedConnection(std::move(poseChangedConnection))
					{
					}
				};

				boost::signals2::signal
				<
					void
					(
						const boost::qvm::vec<std::pair<Geometry::Length, Geometry::Length>, 3> &,
						const boost::qvm::vec<std::pair<Geometry::Length, Geometry::Length>, 3> &
					)
				>
				mScrollRangeChanged;

				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)>
				mScrollPositionChanged;

				boost::signals2::signal
				<
					void
					(
						const boost::qvm::vec<Geometry::Length, 3> &,
						const boost::qvm::vec<Geometry::Length, 3> &
					)
				>
				mScrollContentSizeChanged;

				Widget *mWidget;
				WidgetInfo mWidgetInfo;
				boost::qvm::vec<bool, 3> mScrollableDimensions;
				boost::qvm::vec<Geometry::Length, 3> mScrollPosition;
				boost::qvm::vec<Geometry::Length, 3> mScrollWindowOffset;
				boost::qvm::vec<Geometry::Length, 3> mScrollWindowSize;

				std::unique_ptr<Features::RangeSlider> mScrollBarX;
				std::unique_ptr<Features::RangeSlider> mScrollBarY;
				std::unique_ptr<Features::RangeSlider> mScrollBarZ;

				std::unique_ptr<Xr::detail::Parts::InsideOutCube> mScrollWindowBox;

				ScrollBarVisibility mScrollBarPVisibility;
				ScrollBarVisibility mScrollBarSVisibility;
				ScrollBarVisibility mScrollBarTVisibility;

				std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;

				template <typename Dim>
				std::shared_ptr<Sources::Source<std::pair<double, double>>> CreateScrollValueSource();

				template <typename Dim>
				std::shared_ptr<Sources::Source<double>> CreateScrollBoundSource(double factor);

				template <typename Dim>
				std::unique_ptr<Features::RangeSlider> CreateScrollBar();

				template <typename Dim>
				bool GetIsScrollBarVisible(ScrollBarVisibility visibility);

				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;

				virtual bool GetGrabTargetableImpl() const override;

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;

				void SetWidgetImpl(Widget *widget);
				void SetWidgetImpl(Widget *widget, SizeMode sizeMode);

				virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
				
				virtual void HandleArrangementSizeConstraintsChanged
				(
					Widget *widget,
					const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints
				) override;

				virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
				
				virtual void HandleWidgetReleased(Widget *widget) override;

				void HandleGrabMove(std::shared_ptr<Gestures::Grab> grab, const Pose &oldPose, const Pose &newPose);

				void UpdateSizeConstraints();
				void UpdateWidgetPose();
				void UpdateScrollWindowAndScrollBars();
				void UpdateWidgetRules();
				void UpdateWidgetSize();
		};

		inline Widget *ScrollableContainer::GetWidget()
		{
			return mWidget;
		}

		template <typename W>
		inline W *ScrollableContainer::SetWidget(W *widget)
		{
			SetWidgetImpl(widget);
			return widget;
		}

		template <typename W>
		inline W *ScrollableContainer::SetWidget(W *widget, SizeMode sizeMode)
		{
			SetWidgetImpl(widget, sizeMode);
			return widget;
		}

		template <typename W, typename... Args>
		inline const std::shared_ptr<W> &ScrollableContainer::SetWidget(const std::shared_ptr<W> &widget, Args&&... args)
		{
			SetWidgetImpl(widget.get(), std::forward<Args>(args)...);
			return AddChild(widget);
		}

		template <typename W, typename... Args>
		inline void ScrollableContainer::SetWidget(std::unique_ptr<W> &&widget, Args&&... args)
		{
			SetWidgetImpl(widget.get(), std::forward<Args>(args)...);
			AddChild(std::move(widget));
		}

		template <typename W, typename... Args>
		std::unique_ptr<W> &ScrollableContainer::SetWidgetUnowned(std::unique_ptr<W> &widget, Args&&... args)
		{
			SetWidget(widget.get(), std::forward<Args>(args)...);
			return widget;
		}

		template <typename W, typename... Args>
		std::unique_ptr<W> &&ScrollableContainer::SetWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
		{
			SetWidget(widget.get(), std::forward<Args>(args)...);
			return move(widget);
		}
	}
}

#endif
