#ifndef Unicorn_Xr_Widgets_Containers_detail_ScrollableContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_ScrollableContainer_hpp

#include <memory>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/detail/Parts/InsideOutCube.hpp"
#include "Unicorn/Xr/SizeSpecs.hpp"

#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Unicorn/Xr/Gestures/Grab.hpp"
#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"

#include "Unicorn/Xr/Widgets/Features/RangeSlider.hpp"

namespace Unicorn::Xr
{
	namespace Sources
	{
		template <typename T>
		class Source;
	}

	namespace Widgets
	{
		class Widget;

		namespace Containers::detail
		{
			template <typename BaseContainer>
			class ScrollableContainer :
				public BaseContainer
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

					ScrollableContainer(const Utils::Text::utf8 &name);
					virtual ~ScrollableContainer() = default;

					virtual bool GetGrabTargetable() const override;

					template <typename W>
					W *SetWidget(W *widget);
					template <typename W>
					W *SetWidget(W *widget, SizeMode sizeMode);

					template <typename W>
					const std::shared_ptr<W> &SetWidget(const std::shared_ptr<W> &widget);
					template <typename W>
					const std::shared_ptr<W> &SetWidget(const std::shared_ptr<W> &widget, SizeMode sizeMode);

					virtual void RemoveWidget(Widget *widget) override;
					void RemoveWidget(const std::shared_ptr<Widget> &widget);

					SizeMode GetWidgetSizeMode() const;
					void SetWidgetSizeMode(SizeMode sizeMode);

					ScrollBarVisibility GetPrimaryScrollBarVisibility() const;
					void SetPrimaryScrollBarVisibility(ScrollBarVisibility visibility);
					ScrollBarVisibility GetSecondaryScrollBarVisibility() const;
					void SetSecondaryScrollBarVisibility(ScrollBarVisibility visibility);

				protected:
					boost::qvm::vec<Geometry::Length, 3> GetScrollPosition() const;
					void SetScrollPosition(const boost::qvm::vec<Geometry::Length, 3> &scrollPosition);
					boost::qvm::vec<Geometry::Length, 3> GetScrollWindowSize() const;
					boost::qvm::vec<Geometry::Length, 3> GetScrollContentSize() const;

					template <typename H>
					boost::signals2::connection AddScrollPositionChangedHandler(H &&handler)
					{
						return mScrollPositionChanged.connect(std::forward<H>(handler));
					}

					ScrollBarVisibility GetTertiaryScrollBarVisibility() const;
					void SetTertiaryScrollBarVisibility(ScrollBarVisibility visibility);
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

					virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
					virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;

					virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
					virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;

					void SetWidgetImpl(Widget *widget);
					void SetWidgetImpl(Widget *widget, SizeMode sizeMode);
					void SetWidgetImpl(const std::shared_ptr<Widget> &widget);
					void SetWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);

					virtual void HandleWidgetSizeSpecsChanged
					(
						Widget *widget,
						const SizeSpecs &oldArrangementSizeSpecs,
						const SizeSpecs &newArrangementSizeSpecs
					) override;

					virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
					virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
					virtual void HandleWidgetReleased(Widget *widget) override;

					void HandleGrabMove(std::shared_ptr<Gestures::Grab> grab, const Pose &oldPose, const Pose &newPose);

					void UpdateSizeSpecs();
					void UpdateWidgetPose();
					void UpdateScrollWindowAndScrollBars();
					void UpdateWidgetRules();
					void UpdateWidgetSize();
			};

			template <typename BaseContainer>
			template <typename W>
			W *ScrollableContainer<BaseContainer>::SetWidget(W *widget)
			{
				SetWidgetImpl(widget);
				return widget;
			}

			template <typename BaseContainer>
			template <typename W>
			W *ScrollableContainer<BaseContainer>::SetWidget(W *widget, SizeMode sizeMode)
			{
				SetWidgetImpl(widget, sizeMode);
				return widget;
			}

			template <typename BaseContainer>
			template <typename W>
			const std::shared_ptr<W> &ScrollableContainer<BaseContainer>::SetWidget(const std::shared_ptr<W> &widget)
			{
				SetWidgetImpl(widget);
				return widget;
			}

			template <typename BaseContainer>
			template <typename W>
			const std::shared_ptr<W> &ScrollableContainer<BaseContainer>::SetWidget(const std::shared_ptr<W> &widget, SizeMode sizeMode)
			{
				SetWidgetImpl(widget, sizeMode);
				return widget;
			}

			template <typename BaseContainer>
			void ScrollableContainer<BaseContainer>::RemoveWidget(const std::shared_ptr<Widget> &widget)
			{
				RemoveWidget(widget.get());
			}
		}
	}
}

#endif
