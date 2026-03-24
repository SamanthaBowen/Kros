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

#ifndef Kros_XrUi_Widgets_Widget
#define Kros_XrUi_Widgets_Widget

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include <Kros/Utils/array_view.hpp>

#include "Kros/XrUi/SizeConstraints.hpp"
#include "Kros/XrUi/UiElement.hpp"
#include "Kros/XrUi/detail/Parts/WireCube.hpp"
#include "Kros/XrUi/Styling/StylePseudoTag.hpp"

#include "Boxings/Boxing.hpp"

namespace Kros::XrUi
{
	namespace Gestures
	{
		class Grab;
		class Push;
		class Touch;
	}

	namespace Widgets
	{
		namespace Containers
		{
			class Container;
		}

		//! \brief Base class of user control Entities that can react to user gestures and input.
		class Widget :
			public UiElement
		{
			friend Boxing;
			friend Containers::Container;

			public:
				Widget();
				Widget(const Utils::Text::utf8 &name);
				Widget(Utils::Text::utf8 &&name);

				virtual ~Widget();

				Containers::Container *GetContainer();
				const Containers::Container *GetContainer() const;

				/*!
					\brief Set the pose of this Widget within its parent.

					If this Widget is inside a Container, an exception will be thrown unless Container.GetWidgetProgrammerMovable() is true.
				*/
				void SetPose(Pose pose);
				void SetPose(boost::qvm::vec<Geometry::Length, 3> position);
				void SetPose(Geometry::Length x, Geometry::Length y, Geometry::Length z);

				void SetPose
				(
					boost::qvm::vec<Geometry::Length, 3> position,
					boost::qvm::quat<double> orientation
				);

				void SetPosition(boost::qvm::vec<Geometry::Length, 3> position);
				void SetPosition(Geometry::Length x, Geometry::Length y, Geometry::Length z);
				void SetOrientation(boost::qvm::quat<double> orientation);
				void SetAbsoluteOrientation(boost::qvm::quat<double> orientation);

				boost::qvm::vec<Geometry::Length, 3> GetSize() const;							//!< \brief Get this widgets's size.
				void SetSpecifiedSize(const Styling::SizeSpec &size);
				void SetSpecifiedSize(boost::qvm::vec<Geometry::Length, 3> size);
				void SetSpecifiedSize(boost::qvm::vec<Geometry::Length, 2> size);
				void SetSpecifiedSize(Styling::SizeLengthSpec width, Styling::SizeLengthSpec height);
				void SetSpecifiedSize(Styling::SizeLengthSpec width, Styling::SizeLengthSpec height, Styling::SizeLengthSpec depth);
				//void SetSize(boost::qvm::vec<Geometry::Length, 3> size);							//!< \brief Set this widgets's size.
				//void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);	//!< \brief Set this widgets's size.
				// TODO: ? void SetSize(double width, double height, double depth);	//!< \brief Set this widgets's size.
				// TODO: void SetSpecifiedSize(boost::qvm::vec<Geometry::Length, 3> size);		//!< \brief Set this widgets's specified size in specified style.

				/*!
					\param handler A function object with signiture `void (const boost::qvm::vec<Geometry::Length, 3>& oldValue, const boost::qvm::vec<Geometry::Length, 3>& newValue)`.
				*/
				template <typename Handler>
				boost::signals2::connection AddSizeChangedHandler(Handler &&handler);

				template <typename Handler>
				void RemoveSizeChangedHandler(Handler &&handler);

				const SizeConstraints &GetSizeConstraints() const;					//!< \return This widgets's minimum, preferred, and maximum sizes.
				const boost::qvm::vec<Geometry::Length, 3> &GetMinimumSize() const;	//!< \return This widgets's minimum size.
				const boost::qvm::vec<Geometry::Length, 3> &GetMaximumSize() const;	//!< \return This widgets's maximum size.

				Styling::SizeSemiresolved GetSemiresolvedArrangementSize() const;
				boost::qvm::vec<Geometry::Length, 3> GetMinimumResolvedArrangementSize() const;
				boost::qvm::vec<Geometry::Length, 3> GetPreferredResolvedArrangementSize() const;

				template <typename Handler>
				boost::signals2::connection AddSemiresolvedArrangementSizeChangedHandler(Handler &&handler);

				const Geometry::Box &GetArrangementBox() const;
				Pose GetArrangementPose() const;
				Pose GetArrangementAbsolutePose() const;
				boost::qvm::vec<Geometry::Length, 3> GetArrangementSize() const;

				template <typename Handler>
				boost::signals2::connection AddArrangementBoxChangedHandler(Handler &&handler);

				/*!
					\brief Gets this widget's preferred size.

					The preferred size is used when the specified size is Auto
					leaves unaltered.

					\return This widgets's preferred size.
				*/
				boost::qvm::vec<Geometry::Length, 3> GetPreferredSize() const;

				boost::qvm::vec<Geometry::Length, 3> GetPreferredArrangementSize() const;

				virtual std::shared_ptr<Styling::Stylesheet> GetSpecifiedStylesheet() const override final;
				void SetSpecifiedStylesheet(std::shared_ptr<Styling::Stylesheet> stylesheet);

				//! \brief Get the preferred Flow of the effective Style.
				Styling::Flow GetEffectiveFlow() const;

				//! \param handler A function object with signiture `void (const SizeConstraints& oldValue, const SizeConstraints& newValue)`.
				template <typename Handler>
				boost::signals2::connection AddSizeConstraintsChangedHandler(Handler &&handler);

				template <typename Handler>
				boost::signals2::connection AddArrangementSizeConstraintsChangedHandler(Handler &&handler);

				template <typename Func>
				boost::signals2::connection AddMinimumSizeChangedHandler(Func &&func) { return mSizeMinimumChanged.connect(func); }
				template <typename Func>
				boost::signals2::connection AddMaximumSizeChangedHandler(Func &&func) { return mSizeMaximumChanged.connect(func); }
				template <typename Func>
				boost::signals2::connection AddPreferredSizeChangedHandler(Func &&func) { return mSizePreferredChanged.connect(func); }

				bool GetIsBeingDragged() const;

				template <typename Handler>
				boost::signals2::connection AddIsBeingDraggedChangedHandler(Handler &&handler);

				void SetDebugSizeBoxIsVisible(bool isVisible);
				void SetDebugPreferredSizeBoxIsVisible(bool isVisible);
				void SetDebugArrangementBoxIsVisible(bool isVisible);
			protected:
				void SetSizeConstraints(const SizeConstraints &sizeConstraints);

				void SetSizeConstraints
				(
					const boost::qvm::vec<Geometry::Length, 3> &minimumSize,
					const boost::qvm::vec<Geometry::Length, 3> &preferredSize,
					const boost::qvm::vec<Geometry::Length, 3> &maximumSize
				);

				void SetMinimumSize(const boost::qvm::vec<Geometry::Length, 3> &minimumSize);
				void SetMinimumSize(Geometry::Length minimumWidth, Geometry::Length minimumHeight, Geometry::Length minimumDepth);
				void SetMaximumSize(const boost::qvm::vec<Geometry::Length, 3> &maximumSize);
				void SetMaximumSize(Geometry::Length maximumWidth, Geometry::Length maximumHeight, Geometry::Length maximumDepth);
				void SetPreferredSize(const boost::qvm::vec<Geometry::Length, 3> &preferredSize);
				void SetPreferredSize(Geometry::Length preferredWidth, Geometry::Length preferredHeight, Geometry::Length preferredDepth);

				void SetGestureBoundingBox(const Geometry::Box &gestureBoundingBox);
				void SetGestureBoundingBox(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size);

				void SetArrangementBox(Widget *widget, const Geometry::Box &box);
				
				void SetArrangementBox
				(
					Widget *widget,
					const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size
				);

				void SetArrangementSize(Widget* widget, boost::qvm::vec<Geometry::Length, 3> size);

				virtual void HandleSizeChanged
				(
					const boost::qvm::vec<Geometry::Length, 3> &oldSize,
					const boost::qvm::vec<Geometry::Length, 3> &newSize
				) {}

				// HACK: Seems to only be overriden by TextLineField, for hacky reasons.
				virtual void HandlePreferredSizeChanged
				(
					const boost::qvm::vec<Geometry::Length, 3> &oldPreferredSize,
					const boost::qvm::vec<Geometry::Length, 3> &newPreferredSize
				) {}
			private:
				using Entity::SetPose;
				using Entity::SetPosition;
				using Entity::SetOrientation;
				using Entity::SetAbsoluteOrientation;

				Geometry::Box mArrangementBox;

				boost::signals2::scoped_connection mIsPresentedEffectiveChangedConnection;
				boost::signals2::scoped_connection mStyleEffectiveChangedConnection;

				boost::qvm::vec<Geometry::Length, 3> mSize;
				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizeChanged;

				SizeConstraints mSizeConstraints;
				boost::signals2::signal<void (const SizeConstraints &, const SizeConstraints &)> mSizeConstraintsChanged;
				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizeMinimumChanged;
				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizePreferredChanged;
				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizeMaximumChanged;

				boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mArrangementBoxChanged;
				boost::signals2::signal<void (const Styling::SizeSemiresolved &, const Styling::SizeSemiresolved &)> mArrangementSizeSemiresolvedChanged;
				boost::signals2::signal<void (const SizeConstraints &, const SizeConstraints &)> mArrangementSizeConstraintsChanged;

				std::shared_ptr<Styling::Stylesheet> mStylesheetSpecified;

				std::unique_ptr<XrUi::detail::Parts::WireCube> mDebugSizeBox;
				std::unique_ptr<XrUi::detail::Parts::WireCube> mDebugSizePreferredBox;
				std::unique_ptr<XrUi::detail::Parts::WireCube> mDebugSizeMinimumBox;
				std::unique_ptr<XrUi::detail::Parts::WireCube> mDebugArrangementBox;

				Styling::StylePseudoTagSwitch<1> mStyleBeingDraggedSwitch;
				Boxing mBoxing;
				boost::signals2::scoped_connection mBoxingGrabbedConnection;

				using UiElement::SetGestureBoundingBox;

				void SetArrangementBoxInternal(const Geometry::Box &box);
				void SetArrangementBoxInternal(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size);
				void SetArrangementPoseInternal(Pose pose);
				void SetArrangementPoseInternal(boost::qvm::vec<Geometry::Length, 3> position, boost::qvm::quat<double> orientation);
				void SetArrangementAbsolutePoseInternal(Pose pose);
				void SetArrangementSizeInternal(boost::qvm::vec<Geometry::Length, 3> size);
				void OnArrangementBoxChanged(const Geometry::Box &oldBox, const Geometry::Box &newBox);
				void UpdateSelfLayoutSize();

				void OnSizeChanged(boost::qvm::vec<Geometry::Length, 3> oldSize, boost::qvm::vec<Geometry::Length, 3> newSize);

				void OnSizeConstraintsChanged(const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints);
				void OnPreferredSizeChanged(const Geometry::Size &oldPreferredSize, const Geometry::Size &newPreferredSize);
				void OnArrangementSemiresolvedSizeChanged(const Styling::SizeSemiresolved &oldSize, const Styling::SizeSemiresolved &newSize);

				void OnStylesheetChanged(const std::shared_ptr<Styling::Stylesheet> &oldStylesheet, const std::shared_ptr<Styling::Stylesheet> &newStylesheet);
		};

		inline void Widget::SetPose
		(
			boost::qvm::vec<Geometry::Length, 3> position,
			boost::qvm::quat<double> orientation
		)
		{
			SetPose(Pose(position, orientation));
		}

		inline void Widget::SetPose(boost::qvm::vec<Geometry::Length, 3> position)
		{
			SetPose(Pose(position));
		}

		inline void Widget::SetPose(Geometry::Length x, Geometry::Length y, Geometry::Length z)
		{
			SetPose({x, y, z});
		}

		inline void Widget::SetPosition(boost::qvm::vec<Geometry::Length, 3> position)
		{
			SetPose(Pose(position, GetOrientation()));
		}

		inline void Widget::SetPosition(Geometry::Length x, Geometry::Length y, Geometry::Length z)
		{
			SetPosition({ x, y, z });
		}

		inline void Widget::SetOrientation(boost::qvm::quat<double> orientation)
		{
			SetPose(Pose(GetPosition(), orientation));
		}

		inline boost::qvm::vec<Geometry::Length, 3> Widget::GetSize() const
		{
			return mSize;
		}

		inline const Geometry::Box &Widget::GetArrangementBox() const
		{
			return mArrangementBox;
		}

		inline void Widget::SetArrangementBoxInternal(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size)
		{
			SetArrangementBoxInternal(Geometry::Box(pose, size));
		}

		inline Pose Widget::GetArrangementPose() const
		{
			return mArrangementBox.Pose;
		}

		inline void Widget::SetArrangementPoseInternal(boost::qvm::vec<Geometry::Length, 3> position, boost::qvm::quat<double> orientation)
		{
			return SetArrangementPoseInternal(Pose(position, orientation));
		}

		inline boost::qvm::vec<Geometry::Length, 3> Widget::GetArrangementSize() const
		{
			return mArrangementBox.Size;
		}

		template <typename Handler>
		inline boost::signals2::connection Widget::AddArrangementBoxChangedHandler(Handler &&handler)
		{
			return mArrangementBoxChanged.connect(std::forward<Handler>(handler));
		}

		inline void Widget::SetSpecifiedSize(boost::qvm::vec<Geometry::Length, 3> size)
		{
			SetSpecifiedSize(Styling::SizeSpec(size));
		}

		inline void Widget::SetSpecifiedSize(boost::qvm::vec<Geometry::Length, 2> size)
		{
			SetSpecifiedSize(boost::qvm::X(size), boost::qvm::Y(size));
		}

		inline void Widget::SetSpecifiedSize(Styling::SizeLengthSpec width, Styling::SizeLengthSpec height, Styling::SizeLengthSpec depth)
		{
			SetSpecifiedSize(Styling::PhysicalSizeSpec { width, height, depth });
		}

		inline void Widget::SetSpecifiedSize(Styling::SizeLengthSpec width, Styling::SizeLengthSpec height)
		{
			SetSpecifiedSize(width, height, Styling::SizeLengthSpec::Unspecified);
		}

		template <typename Handler>
		inline boost::signals2::connection Widget::AddSizeChangedHandler(Handler &&handler)
		{
			return mSizeChanged.connect(std::forward<Handler>(handler));
		}
		
		template <typename Handler>
		inline void Widget::RemoveSizeChangedHandler(Handler &&handler)
		{
			mSizeChanged.disconnect(std::forward<Handler>(handler));
		}

		inline const SizeConstraints &Widget::GetSizeConstraints() const
		{
			return mSizeConstraints;
		}

		inline const boost::qvm::vec<Geometry::Length, 3> &Widget::GetMinimumSize() const
		{
			return GetSizeConstraints().Minimum;
		}

		inline const boost::qvm::vec<Geometry::Length, 3> &Widget::GetMaximumSize() const
		{
			return GetSizeConstraints().Maximum;
		}

		inline boost::qvm::vec<Geometry::Length, 3> Widget::GetPreferredSize() const
		{
			return GetSizeConstraints().Preferred;
		}

		inline void Widget::SetSizeConstraints
		(
			const boost::qvm::vec<Geometry::Length, 3> &minimumSize,
			const boost::qvm::vec<Geometry::Length, 3> &preferredSize,
			const boost::qvm::vec<Geometry::Length, 3> &maximumSize
		)
		{
			return SetSizeConstraints(SizeConstraints(minimumSize, preferredSize, maximumSize));
		}

		inline void Widget::SetMinimumSize(Geometry::Length minimumWidth, Geometry::Length minimumHeight, Geometry::Length minimumDepth)
		{
			SetMinimumSize({ minimumWidth, minimumHeight, minimumDepth });
		}

		inline void Widget::SetMaximumSize(Geometry::Length maximumWidth, Geometry::Length maximumHeight, Geometry::Length maximumDepth)
		{
			SetMaximumSize({ maximumWidth, maximumHeight, maximumDepth });
		}

		inline void Widget::SetPreferredSize(Geometry::Length preferredWidth, Geometry::Length preferredHeight, Geometry::Length preferredDepth)
		{
			SetPreferredSize({ preferredWidth, preferredHeight, preferredDepth });
		}

		template <typename Handler>
		inline boost::signals2::connection Widget::AddSizeConstraintsChangedHandler(Handler &&handler)
		{
			return mSizeConstraintsChanged.connect(std::forward<Handler>(handler));
		}

		template <typename Handler>
		inline boost::signals2::connection Widget::AddArrangementSizeConstraintsChangedHandler(Handler &&handler)
		{
			return mArrangementSizeConstraintsChanged.connect(std::forward<Handler>(handler));
		}

		template <typename Handler>
		inline boost::signals2::connection Widget::AddSemiresolvedArrangementSizeChangedHandler(Handler &&handler)
		{
			return mArrangementSizeSemiresolvedChanged.connect(std::forward<Handler>(handler));
		}

		inline void Widget::SetGestureBoundingBox
		(
			const Pose &pose,
			const boost::qvm::vec<Geometry::Length, 3> &size
		)
		{
			SetGestureBoundingBox(Geometry::Box(pose, size));
		}

		template <typename Handler>
		inline boost::signals2::connection Widget::AddIsBeingDraggedChangedHandler(Handler &&handler)
		{
			return mBoxing.AddGrabbedChangedHandler(std::forward<Handler>(handler));
		}
	}
}

#include "Containers/Container.hpp"

#endif
