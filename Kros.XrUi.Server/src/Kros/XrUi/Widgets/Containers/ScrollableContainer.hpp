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

#ifndef Kros_XrUi_Widgets_Containers_ScrollableContainer_hpp
#define Kros_XrUi_Widgets_Containers_ScrollableContainer_hpp

#include <memory>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/connection.hpp>

#include <Kros/Utils/Geometry/Vec.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/detail/Parts/InsideOutCube.hpp"

#include "Kros/XrUi/Geometry/Box.hpp"
#include "Kros/XrUi/Gestures/Grab.hpp"
#include "Kros/XrUi/Gestures/RelativeGrab.hpp"

#include "Kros/XrUi/Widgets/Features/RangeSlider.hpp"

#include "Container.hpp"

namespace Kros::XrUi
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

				Utils::Geometry::Vec3<bool> GetScrollableDimensions() const;
				void SetScrollableDimensions(Utils::Geometry::Vec3<bool> resizableDimensions);
			private:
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
						const Utils::Geometry::Vec3<std::pair<Geometry::Length, Geometry::Length>> &,
						const Utils::Geometry::Vec3<std::pair<Geometry::Length, Geometry::Length>> &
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
				Utils::Geometry::Vec3<bool> mScrollableDimensions;
				boost::qvm::vec<Geometry::Length, 3> mScrollPosition;
				boost::qvm::vec<Geometry::Length, 3> mScrollWindowOffset;
				boost::qvm::vec<Geometry::Length, 3> mScrollWindowSize;

				std::unique_ptr<Features::RangeSlider> mScrollBarX;
				std::unique_ptr<Features::RangeSlider> mScrollBarY;
				std::unique_ptr<Features::RangeSlider> mScrollBarZ;

				std::unique_ptr<XrUi::detail::Parts::InsideOutCube> mScrollWindowBox;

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

				virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
				
				virtual void HandleArrangementSizeConstraintsChanged
				(
					Widget *widget,
					const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints
				) override;

				virtual void HandleWidgetReleased(Widget *widget) override;

				void HandleGrabMove(std::shared_ptr<Gestures::Grab> grab, const Pose &oldPose, const Pose &newPose);

				void UpdateWidgetRules();
				void UpdateSizeConstraints();
				void UpdateWidgetArrangementSize();

				void UpdateWidgetPose();
				void UpdateScrollWindowAndScrollBars();

				void UpdateWidgetClipBox();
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
