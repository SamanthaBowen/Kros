#ifndef Unicorn_Xr_Widgets_Features_SliderBase_hpp
#define Unicorn_Xr_Widgets_Features_SliderBase_hpp

#include <map>
#include <vector>

#include "Unicorn/Xr/detail/Parts/Plane.hpp"
#include "Unicorn/Xr/Layout/Direction.hpp"
#include "Unicorn/Xr/Sources/Source.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"

#include "Widget.hpp"
#include "detail/SliderEndHandle.hpp"
#include "detail/SliderMidHandle.hpp"
#include "detail/SliderTrackSegment.hpp"
#include "detail/SliderTrackTick.hpp"

namespace Unicorn::Xr::Widgets
{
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
			SliderBase(Layout::Direction direction);
			SliderBase(const Utils::Text::utf8 &name, Layout::Direction direction);

			SliderBase
			(
				const std::shared_ptr<Sources::Source<double>> &minimumSource,
				const std::shared_ptr<Sources::Source<double>> &maximumSource,
				Layout::Direction direction
			);

			SliderBase
			(
				const Utils::Text::utf8 &name,
				const std::shared_ptr<Sources::Source<double>> &minimumSource,
				const std::shared_ptr<Sources::Source<double>> &maximumSource,
				Layout::Direction direction
			);

			virtual ~SliderBase() = default;

			Layout::Direction GetDirection() const;
			void SetDirection(const Layout::Direction &direction);
			std::shared_ptr<Sources::Source<Layout::Direction>> GetDirectionSource() const;
			void SetDirectionSource(const std::shared_ptr<Sources::Source<Layout::Direction>> &directionSource);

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

			detail::SliderEndHandle *CreateEndHandle
			(
				std::shared_ptr<Sources::Source<double>> valueSource,
				std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
			);
			detail::SliderMidHandle *CreateMidHandle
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

			Geometry::Length MapValueToPa(double value) const;

			double SnapValueToNearestTick(double value);
			std::pair<double, double> SnapValueToNearestTick(std::pair<double, double> value);
		private:
			Sources::WrapperSource<Layout::Direction> mDirectionSource;
			Sources::WrapperSource<double> mMinimumSource;
			Sources::WrapperSource<double> mMaximumSource;
			Sources::WrapperSource<bool> mSnapsToTicksSource;

			std::vector<std::unique_ptr<detail::SliderEndHandle>> mEndHandles;
			std::vector<std::unique_ptr<detail::SliderMidHandle>> mMidHandles;
			std::unique_ptr<Xr::detail::Parts::Plane> mTrackStart;
			std::unique_ptr<Xr::detail::Parts::Plane> mTrackEnd;
			std::vector<std::unique_ptr<detail::SliderTrackSegment>> mTrackSegments;
			std::unique_ptr<detail::SliderTrackTick> mTrackTickStart;
			std::unique_ptr<detail::SliderTrackTick> mTrackTickEnd;
			std::map<double, std::unique_ptr<detail::SliderTrackTick>> mTrackTicksExtra;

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
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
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

			void UpdateSizeConstraints();

			void UpdateTrack();
			void UpdateDirection();
			void UpdateThicknesses();
			void UpdateTrackArrangement();
			void UpdateHandleArrangement(detail::SliderEndHandle *handle);
			void UpdateHandleArrangement(detail::SliderMidHandle *handle);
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
		switch (mDirectionSource.GetValue().GetPhysicalDirection(GetLayoutFlow()).Axis)
		{
			case Layout::Axis::X:
				return boost::qvm::X(vec);
			case Layout::Axis::Y:
				return boost::qvm::Y(vec);
			case Layout::Axis::Z:
				return boost::qvm::Z(vec);
			default:
				throw std::logic_error("Internal Unicorn Error: Given non-physical axis.");
		}
	}

	template <typename V, typename E>
	E &SliderBase::Pa(V &vec) const
	{
		switch (mDirectionSource.GetValue().GetPhysicalDirection(GetLayoutFlow()).Axis)
		{
			case Layout::Axis::X:
				return boost::qvm::X(vec);
			case Layout::Axis::Y:
				return boost::qvm::Y(vec);
			case Layout::Axis::Z:
				return boost::qvm::Z(vec);
			default:
				throw std::logic_error("Internal Unicorn Error: Given non-physical axis.");
		}
	}

	template <typename V, typename E>
	E SliderBase::Pd(const V &vec) const
	{
		const auto physicalDirection = mDirectionSource.GetValue().GetPhysicalDirection(GetLayoutFlow());

		switch (physicalDirection.Axis)
		{
			case Layout::Axis::X:
				switch (physicalDirection.LinearDirection)
				{
					case Layout::LinearDirection::Decreasing:
						return -boost::qvm::X(vec);
					case Layout::LinearDirection::Increasing:
						return boost::qvm::X(vec);
					case Layout::LinearDirection::Auto:
						throw std::invalid_argument("Argument must be a Physical Content Direction");
				}
				break;
			case Layout::Axis::Y:
				switch (physicalDirection.LinearDirection)
				{
					case Layout::LinearDirection::Decreasing:
						return -boost::qvm::Y(vec);
					case Layout::LinearDirection::Increasing:
						return boost::qvm::Y(vec);
					case Layout::LinearDirection::Auto:
						throw std::invalid_argument("Argument must be a Physical Content Direction");
				}
				break;
			case Layout::Axis::Z:
				switch (physicalDirection.LinearDirection)
				{
					case Layout::LinearDirection::Decreasing:
						return -boost::qvm::Z(vec);
					case Layout::LinearDirection::Increasing:
						return boost::qvm::Z(vec);
					case Layout::LinearDirection::Auto:
						throw std::invalid_argument("Argument must be a Physical Content Direction");
				}
				break;
			case Layout::Axis::LogicalPrimary:
			case Layout::Axis::LogicalSecondary:
			case Layout::Axis::LogicalTertiary:
				throw std::invalid_argument("Argument must be a Physical Content Direction");
		}

		throw std::invalid_argument("Invalid enum value");
	}
}

#endif
