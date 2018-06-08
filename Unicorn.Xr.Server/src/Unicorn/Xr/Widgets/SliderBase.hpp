#ifndef Unicorn_Xr_Widgets_Features_SliderBase_hpp
#define Unicorn_Xr_Widgets_Features_SliderBase_hpp

#include <map>
#include <vector>

#include "Widget.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Parts/Cube.hpp"
#include "Unicorn/Xr/Parts/Plane.hpp"
#include "Unicorn/Xr/Sources/Source.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	namespace detail
	{
		class SliderHandle;
		class SliderEndHandle;
		class SliderMidHandle;
		class SliderTrackSegment;
		class SliderTrackTick;
	}

	namespace Features
	{
		class RangeSlider;
		class ScalarSlider;
	}

	class SliderBase :
		public Widget
	{
		friend class Features::RangeSlider;
		friend class Features::ScalarSlider;

		public:
			SliderBase(Flow::ContentDirection direction);
			SliderBase(const Utils::Text::utf8 &name, Flow::ContentDirection direction);

			SliderBase
			(
				const std::shared_ptr<Sources::Source<double>> &minimumSource,
				const std::shared_ptr<Sources::Source<double>> &maximumSource,
				Flow::ContentDirection direction
			);

			SliderBase
			(
				const Utils::Text::utf8 &name,
				const std::shared_ptr<Sources::Source<double>> &minimumSource,
				const std::shared_ptr<Sources::Source<double>> &maximumSource,
				Flow::ContentDirection direction
			);

			Flow::ContentDirection GetDirection() const;
			void SetDirection(const Flow::ContentDirection &direction);
			std::shared_ptr<Sources::Source<Flow::ContentDirection>> GetDirectionSource() const;
			void SetDirectionSource(const std::shared_ptr<Sources::Source<Flow::ContentDirection>> &directionSource);

			double GetMinimum() const;
			void SetMinimum(double minimum);
			std::shared_ptr<Sources::Source<double>> GetMinimumSource() const;
			void SetMinimumSource(const std::shared_ptr<Sources::Source<double>> &minimumSource);

			double GetMaximum() const;
			void SetMaximum(double maximum);
			std::shared_ptr<Sources::Source<double>> GetMaximumSource() const;
			void SetMaximumSource(const std::shared_ptr<Sources::Source<double>> &maximumSource);

			bool GetSnapsToTicks() const;
			void SetSnapsToTicks(bool snapsToTicks);
			std::shared_ptr<Sources::Source<bool>> GetSnapsToTicksSource() const;
			void SetSnapsToTicksSource(const std::shared_ptr<Sources::Source<bool>> &snapsToTicksSource);

			std::shared_ptr<detail::SliderEndHandle> CreateEndHandle
			(
				std::shared_ptr<Sources::Source<double>> valueSource,
				std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
			);
			std::shared_ptr<detail::SliderMidHandle> CreateMidHandle
			(
				std::shared_ptr<Sources::Source<std::pair<double, double>>> valueSource,
				std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
			);

			/*
			template <typename H>
			boost::signals2::connection AddTickPokedHandler(H &&handler)
			{
				return mTickPoked.connect(std::forward<H>(handler));
			}

			template <typename H>
			boost::signals2::connection AddSegmentPokedHandler(H &&handler)
			{
				return mSegmentPoked.connect(std::forward<H>(handler));
			}
			*/
		protected:
			/* TODO:
			boost::signals2::signal
			<
				void
				(
					const std::shared_ptr<detail::SliderTrackTick> &tick,
					const std::shared_ptr<Gestures::Poke> &poke
				)
			> mTickPoked;

			boost::signals2::signal
			<
				void
				(
					const std::shared_ptr<detail::SliderTrackSegment> &segment,
					const std::shared_ptr<Gestures::Poke> &poke
				)
			> mSegmentPoked;
			*/

			Sources::WrapperSource<double> *GetMinimumWrapperSource();
			Sources::WrapperSource<double> *GetMaximumWrapperSource();

			double MapValueToPa(double value) const;

			double SnapValueToNearestTick(double value);
			std::pair<double, double> SnapValueToNearestTick(std::pair<double, double> value);
		private:
			Sources::WrapperSource<Flow::ContentDirection> mDirectionSource;
			Sources::WrapperSource<double> mMinimumSource;
			Sources::WrapperSource<double> mMaximumSource;
			Sources::WrapperSource<bool> mSnapsToTicksSource;

			std::vector<std::shared_ptr<detail::SliderEndHandle>> mEndHandles;
			std::vector<std::shared_ptr<detail::SliderMidHandle>> mMidHandles;
			std::shared_ptr<Parts::Plane> mTrackStart;
			std::shared_ptr<Parts::Plane> mTrackEnd;
			std::vector<std::shared_ptr<detail::SliderTrackSegment>> mTrackSegments;
			std::shared_ptr<detail::SliderTrackTick> mTrackTickStart;
			std::shared_ptr<detail::SliderTrackTick> mTrackTickEnd;
			std::map<double, std::shared_ptr<detail::SliderTrackTick>> mTrackTicksExtra;

			boost::qvm::vec<double, 3> GetPrimaryAxis() const;

			// Primary aligned, not directed
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E Pa(const V &vec) const;
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E &Pa(V &vec) const;

			// Primary directed, not just aligned
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E Pd(const V &vec) const;

			double GetMinimumNocrash() const;
			double GetMaximumNocrash() const;

			// Physical Properties Changed
			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			virtual void HandleThemeChanged() override;

			// Values Changed
			void HandleEndHandleValueChanged
			(
				detail::SliderEndHandle *handle,
				std::optional<double> oldValue, std::optional<double> newValue
			);
			void HandleMidHandleValueChanged
			(
				detail::SliderMidHandle *handle,
				std::optional<std::pair<double, double>> oldValue, std::optional<std::pair<double, double>> newValue
			);
			void HandleEndHandleBoundsChanged
			(
				detail::SliderEndHandle *handle,
				std::optional<std::pair<double, double>> oldValue,
				std::optional<std::pair<double, double>> newValue
			);
			void HandleMidHandleBoundsChanged
			(
				detail::SliderMidHandle *handle,
				std::optional<std::pair<double, double>> oldValue,
				std::optional<std::pair<double, double>> newValue
			);
			void HandleMinOrMaxChanged();
			void HandleSnapsToTicksChanged();

			// Parts Events
			void HandleEndHandleMoved
			(
				detail::SliderEndHandle *handle,
				const Pose &oldPose, const Pose &newPose
			);
			void HandleEndHandleReleased(detail::SliderEndHandle *handle);
			void HandleMidHandleMoved
			(
				detail::SliderMidHandle *handle,
				const Pose &oldPose, const Pose &newPose
			);
			// TODO: HandleHandleResized for SliderMidHandle
			void HandleMidHandleReleased(detail::SliderMidHandle *handle);
			// TODO: void HandleTickPoked(detail::SliderTrackTick *tick, const std::shared_ptr<Gestures::Poke> &poke);
			// TODO: void HandleSegmentPoked(detail::SliderTrackSegment *segment, const std::shared_ptr<Gestures::Poke> &poke);

			void UpdateSizeSpecs();

			void UpdateTrack();
			void UpdateDirection();
			void UpdateThicknesses();
			void UpdateTrackArrangement();
			void UpdateHandleArrangement(const std::shared_ptr<detail::SliderEndHandle> &handle);
			void UpdateHandleArrangement(const std::shared_ptr<detail::SliderMidHandle> &handle);
	};

	inline Sources::WrapperSource<double> *SliderBase::GetMinimumWrapperSource()
	{
		return &mMinimumSource;
	}

	inline Sources::WrapperSource<double> *SliderBase::GetMaximumWrapperSource()
	{
		return &mMaximumSource;
	}

	template <typename V, typename E>
	E SliderBase::Pa(const V &vec) const
	{
		switch (mDirectionSource.GetValue().GetPhysicalDirection(GetFlow()).Axis)
		{
			case Flow::ContentAxis::X:
				return boost::qvm::X(vec);
			case Flow::ContentAxis::Y:
				return boost::qvm::Y(vec);
			case Flow::ContentAxis::Z:
				return boost::qvm::Z(vec);
			default:
				throw std::logic_error("Internal Unicorn Error: Given non-physical axis.");
		}
	}

	template <typename V, typename E>
	E &SliderBase::Pa(V &vec) const
	{
		switch (mDirectionSource.GetValue().GetPhysicalDirection(GetFlow()).Axis)
		{
			case Flow::ContentAxis::X:
				return boost::qvm::X(vec);
			case Flow::ContentAxis::Y:
				return boost::qvm::Y(vec);
			case Flow::ContentAxis::Z:
				return boost::qvm::Z(vec);
			default:
				throw std::logic_error("Internal Unicorn Error: Given non-physical axis.");
		}
	}

	template <typename V, typename E>
	E SliderBase::Pd(const V &vec) const
	{
		const auto physicalDirection = mDirectionSource.GetValue().GetPhysicalDirection(GetFlow());

		switch (physicalDirection.Axis)
		{
			case Flow::ContentAxis::X:
				switch (physicalDirection.LinearDirection)
				{
					case Flow::ContentLinearDirection::Decreasing:
						return -boost::qvm::X(vec);
					case Flow::ContentLinearDirection::Increasing:
						return boost::qvm::X(vec);
					case Flow::ContentLinearDirection::Auto:
						throw std::invalid_argument("Argument must be a Physical Content Direction");
				}
				break;
			case Flow::ContentAxis::Y:
				switch (physicalDirection.LinearDirection)
				{
					case Flow::ContentLinearDirection::Decreasing:
						return -boost::qvm::Y(vec);
					case Flow::ContentLinearDirection::Increasing:
						return boost::qvm::Y(vec);
					case Flow::ContentLinearDirection::Auto:
						throw std::invalid_argument("Argument must be a Physical Content Direction");
				}
				break;
			case Flow::ContentAxis::Z:
				switch (physicalDirection.LinearDirection)
				{
					case Flow::ContentLinearDirection::Decreasing:
						return -boost::qvm::Z(vec);
					case Flow::ContentLinearDirection::Increasing:
						return boost::qvm::Z(vec);
					case Flow::ContentLinearDirection::Auto:
						throw std::invalid_argument("Argument must be a Physical Content Direction");
				}
				break;
			case Flow::ContentAxis::LogicalPrimary:
			case Flow::ContentAxis::LogicalSecondary:
			case Flow::ContentAxis::LogicalTertiary:
				throw std::invalid_argument("Argument must be a Physical Content Direction");
		}

		throw std::invalid_argument("Invalid enum value");
	}
}
}
}

#endif
