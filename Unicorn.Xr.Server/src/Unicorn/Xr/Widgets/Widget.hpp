#ifndef Unicorn_Xr_Widgets_Widget
#define Unicorn_Xr_Widgets_Widget

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/detail/Basics/Proxy.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Gestures
	{
		class Grab;
		class Push;
		class Touch;
	}

	namespace Widgets
	{
		class Compartment;

		namespace Containers
		{
			class Container;
		}

		/*!
			\brief Base class of user control Entities that can react to user gestures and input.
		*/
		class Widget :
			public Entity
		{
			friend class Compartment;
			friend class Containers::Container;

			public:
				Widget();
				Widget(const Utils::Text::utf8 &name);


				const boost::qvm::vec<double, 3> &GetSize() const;			//!< \return This widgets's size.
				void SetSize(const boost::qvm::vec<double, 3> &size);		//!< \brief Set this widgets's size.
				void SetSize(double width, double height, double depth);	//!< \brief Set this widgets's size.

				template <typename Func>
				boost::signals2::connection AddSizeChangedHandler(Func &&func) { return mSizeChanged.connect(func); }
				template <typename Func>
				void RemoveSizeChangedHandler(Func &&func) { mSizeChanged.disconnect(func); }

				const boost::qvm::vec<double, 3> &GetMinimumSize() const;	//!< \return This widgets's minimum size.
				const boost::qvm::vec<double, 3> &GetMaximumSize() const;	//!< \return This widgets's maximum size.

				/*!
					\brief Gets this widget's preferred size.

					The preferred size is used when IsAutoSized is true for each dimension where the Container (if there is one)
					leaves unaltered.

					\return This widgets's preferred size.
				*/
				const boost::qvm::vec<double, 3> &GetPreferredSize() const;

				bool GetIsAutoSized() const;			//!< \return Whether this widget's size is automatically set.

				/*!
					\brief Sets whether this widget's size is automatically set.

					If IsAutoSized is true, the preferred size is used for each dimension where the Container (if there is one)
					leaves unaltered.

					If the programmer manually calls SetSize, it may cause IsAutoSized to be set to false.
				*/
				void SetIsAutoSized(bool isAutoSized);

				template <typename Func>
				boost::signals2::connection AddMinimumSizeChangedHandler(Func &&func) { return mSizeMinimumChanged.connect(func); }
				template <typename Func>
				void RemoveMinimumSizeChangedHandler(Func &&func) { mSizeMinimumChanged.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddMaximumSizeChangedHandler(Func &&func) { return mSizeMaximumChanged.connect(func); }
				template <typename Func>
				void RemoveMaximumSizeChangedHandler(Func &&func) { mSizeMaximumChanged.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddPreferredSizeChangedHandler(Func &&func) { return mSizePreferredChanged.connect(func); }
				template <typename Func>
				void RemovePreferredSizeChangedHandler(Func &&func) { mSizePreferredChanged.disconnect(func); }

				virtual std::optional<Flow::ContentFlow> GetSpecifiedFlow() const override;
				void SetFlow(std::optional<Flow::ContentFlow> flow);

				template <typename Func>
				boost::signals2::connection AddTargetedByGestureHandler(Func &&func) { return mTargetedByGesture.connect(func); }
				template <typename Func>
				void RemoveTargetedByGestureHandler(Func &&func) { mTargetedByGesture.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddUntargetedByGestureHandler(Func &&func) { return mUntargetedByGesture.connect(func); }
				template <typename Func>
				void RemoveUntargetedByGestureHandler(Func &&func) { mUntargetedByGesture.disconnect(func); }

				void SetDebugSizeBoxVisible(bool debugSizeBoxVisible);
			protected:
				void SetMinimumSize(const boost::qvm::vec<double, 3> &minimumSize);
				void SetMinimumSize(double minimumWidth, double minimumHeight, double minimumDepth);
				void SetMaximumSize(const boost::qvm::vec<double, 3> &maximumSize);
				void SetMaximumSize(double maximumWidth, double maximumHeight, double maximumDepth);
				void SetPreferredSize(const boost::qvm::vec<double, 3> &preferredSize);
				void SetPreferredSize(double preferredWidth, double preferredHeight, double preferredDepth);

				bool GetIsBeingTouched() const;

				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) {}
				virtual void HandlePreferredSizeChanged(const boost::qvm::vec<double, 3> &oldPreferredSize, const boost::qvm::vec<double, 3> &newPreferredSize) {}

				virtual void HandlePointingStarted();
				virtual void HandlePointingEnded();
				virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch);
				virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch);
				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab);
				virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab);
				virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &push);
				virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &push);
			private:
				void SetSize(std::optional<double> width, std::optional<double> height, std::optional<double> depth);

				const boost::qvm::vec<bool, 3> &GetAutoSizing() const;
				void SetAutoSizing(const boost::qvm::vec<bool, 3> &autoSizing);
				void SetAutoSizing(bool autoSizedWidth, bool autoSizedHeight, bool autoSizedDepth);

				struct GestureSubscription
				{
					boost::signals2::scoped_connection UnmadeConnection;

					GestureSubscription(boost::signals2::connection &&unmadeConnection);
				};

				boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizeChanged;
				boost::qvm::vec<double, 3> mSize;

				boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizeMinimumChanged;
				boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizePreferredChanged;
				boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizeMaximumChanged;
				boost::qvm::vec<double, 3> mSizeMinimum;
				boost::qvm::vec<double, 3> mSizePreferred;
				boost::qvm::vec<double, 3> mSizeMaximum;

				bool mIsAutoSized;
				boost::qvm::vec<bool, 3> mAutoSizing;

				std::optional<Flow::ContentFlow> mFlowSpecified;

				boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mTargetedByGesture;
				boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mUntargetedByGesture;

				std::unordered_map<std::shared_ptr<const Gestures::Gesture>, GestureSubscription> mGestureSubscriptions;
				int mPointingCount;
				int mTouchCount;

				boost::signals2::scoped_connection mDebugSizeBoxThemeChangedConnection;
				std::shared_ptr<detail::Basics::Proxy> mDebugSizeBox;

				using Entity::OnSpecifiedFlowChange;
				using Entity::SetGestureBoundingBox;

				boost::qvm::vec<double, 3> GetAutomaticSize() const;
				void SetSizeInternal(const boost::qvm::vec<double, 3> &size);

				virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
				virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
		};

		inline const boost::qvm::vec<double, 3> &Widget::GetSize() const
		{
			return mSize;
		}

		inline void Widget::SetSize(double width, double height, double depth)
		{
			SetSize(boost::qvm::vec<double, 3>{{width, height, depth}});
		}

		inline const boost::qvm::vec<double, 3> &Widget::GetMinimumSize() const
		{
			return mSizeMinimum;
		}

		inline const boost::qvm::vec<double, 3> &Widget::GetMaximumSize() const
		{
			return mSizeMaximum;
		}

		inline const boost::qvm::vec<double, 3> &Widget::GetPreferredSize() const
		{
			return mSizePreferred;
		}

		inline bool Widget::GetIsAutoSized() const
		{
			return mIsAutoSized;
		}

		inline void Widget::SetMinimumSize(double minimumWidth, double minimumHeight, double minimumDepth)
		{
			SetMinimumSize({minimumWidth, minimumHeight, minimumDepth});
		}

		inline void Widget::SetMaximumSize(double maximumWidth, double maximumHeight, double maximumDepth)
		{
			SetMaximumSize({maximumWidth, maximumHeight, maximumDepth});
		}

		inline void Widget::SetPreferredSize(double preferredWidth, double preferredHeight, double preferredDepth)
		{
			SetPreferredSize({preferredWidth, preferredHeight, preferredDepth});
		}

		inline const boost::qvm::vec<bool, 3> &Widget::GetAutoSizing() const
		{
			return mAutoSizing;
		}

		inline void Widget::SetAutoSizing(bool autoSizedWidth, bool autoSizedHeight, bool autoSizedDepth)
		{
			SetAutoSizing({autoSizedWidth, autoSizedHeight, autoSizedDepth});
		}
	}
}
}

#include "../Gestures/Grab.hpp"
#include "../Gestures/Push.hpp"
#include "../Gestures/Touch.hpp"

#endif
