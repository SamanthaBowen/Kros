#ifndef Unicorn_Xr_Widgets_Features_SliderBar_hpp
#define Unicorn_Xr_Widgets_Features_SliderBar_hpp

#include <map>
#include <vector>

#include "Feature.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Parts/Cube.hpp"
#include "Unicorn/Xr/Parts/Plane.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	namespace detail
	{
		class SliderHandle;
		class SliderTrackSegment;
		class SliderTrackTick;
	}

	/*!
		\brief A slider bar that binds to a number value, given a minimum and a maximum.
	*/
	class SliderBar :
		public Feature<double>
	{
		public:
			SliderBar();
			SliderBar(const Utils::Text::utf8 &name);
			SliderBar(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<double>> &source);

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
		private:
			Sources::WrapperSource<Flow::ContentDirection> mDirectionSource;
			Sources::WrapperSource<double> mMinimumSource;
			Sources::WrapperSource<double> mMaximumSource;
			Sources::WrapperSource<bool> mSnapsToTicksSource;

			std::shared_ptr<detail::SliderHandle> mHandle;
			std::shared_ptr<Parts::Plane> mTrackStart;
			std::shared_ptr<Parts::Plane> mTrackEnd;
			std::vector<std::shared_ptr<detail::SliderTrackSegment>> mTrackSegments;
			std::shared_ptr<detail::SliderTrackTick> mTrackTickStart;
			std::shared_ptr<detail::SliderTrackTick> mTrackTickEnd;
			std::map<double, std::shared_ptr<detail::SliderTrackTick>> mTrackTicksExtra;
			std::shared_ptr<Parts::Cube> mFilling;

			// Primary aligned, not directed
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E Pa(const V &vec) const;
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E &Pa(V &vec) const;

			// Primary directed, not just aligned
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E Pd(const V &vec) const;

			double GetValueNocrash() const;
			double GetMinimumNocrash() const;
			double GetMaximumNocrash() const;

			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			virtual void HandleThemeChanged() override;
			virtual void HandleValueChanged(const std::optional<double> &oldValue, const std::optional<double> &newValue) override;
			void HandleMinOrMaxChanged();
			void HandleSnapsToTicksChanged();
			void HandleSliderHandleMoved(const Pose &oldPose, const Pose &newPose);
			void HandleSliderHandleReleased();
			void HandleTickGrabbed(detail::SliderTrackTick *tick, const std::shared_ptr<Gestures::Grab> &grab);

			void UpdateSizeSpecs();
			void UpdateSliderHandlePose();
			void UpdateDirection();
			void UpdateTrackEnds();
			void UpdateTrack();
			void UpdateTrackArrangement();

			double SnapValueToNearestTick(double value);
	};

	template <typename V, typename E>
	E SliderBar::Pa(const V &vec) const
	{
		switch (mDirectionSource.GetValue().GetOrientation(GetFlow()))
		{
			case Flow::ContentOrientation::Horizontal:
			case Flow::ContentOrientation::Auto:
				return boost::qvm::X(vec);
			case Flow::ContentOrientation::Vertical:
				return boost::qvm::Y(vec);
		}
	}

	template <typename V, typename E>
	E &SliderBar::Pa(V &vec) const
	{
		switch (mDirectionSource.GetValue().GetOrientation(GetFlow()))
		{
			case Flow::ContentOrientation::Horizontal:
			case Flow::ContentOrientation::Auto:
				return boost::qvm::X(vec);
			case Flow::ContentOrientation::Vertical:
				return boost::qvm::Y(vec);
		}
	}

	template <typename V, typename E>
	E SliderBar::Pd(const V &vec) const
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
}

#endif
