#ifndef Unicorn_Xr_Widgets_Features_SliderBase_hpp
#define Unicorn_Xr_Widgets_Features_SliderBase_hpp

#include <map>
#include <vector>

#include "Unicorn/Xr/detail/Parts/Plane.hpp"
#include "Unicorn/Xr/Sources/Source.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"
#include "Unicorn/Xr/Styling/DirectionSpec.hpp"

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
			SliderBase(Styling::DirectionSpec direction);
			SliderBase(const Utils::Text::utf8 &name, Styling::DirectionSpec direction);

			SliderBase
			(
				const std::shared_ptr<Sources::Source<double>> &minimumSource,
				const std::shared_ptr<Sources::Source<double>> &maximumSource,
				Styling::DirectionSpec direction
			);

			SliderBase
			(
				const Utils::Text::utf8 &name,
				const std::shared_ptr<Sources::Source<double>> &minimumSource,
				const std::shared_ptr<Sources::Source<double>> &maximumSource,
				Styling::DirectionSpec direction
			);

			virtual ~SliderBase() = default;

			Styling::DirectionSpec GetSpecifiedDirection() const;
			void SetSpecifiedDirection(Styling::DirectionSpec direction);
			Styling::Direction GetEffectiveDirection() const;
			
			/* TODO:
			std::shared_ptr<Sources::Source<Layout::Direction>> GetDirectionSource() const;
			void SetDirectionSource(const std::shared_ptr<Sources::Source<Layout::Direction>> &directionSource);
			*/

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
			Sources::WrapperSource<Styling::DirectionSpec> mDirectionSpecifiedSource;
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

			boost::qvm::vec<double, 3> GetAlongAxisVec() const;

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
			void UpdateEffectiveDirection();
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
}

#endif
