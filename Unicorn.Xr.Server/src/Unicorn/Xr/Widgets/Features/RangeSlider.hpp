#ifndef Unicorn_Xr_Widgets_Features_RangeSlider_hpp
#define Unicorn_Xr_Widgets_Features_RangeSlider_hpp

#include <map>
#include <vector>

#include "Unicorn/Xr/Widgets/SliderBase.hpp"
#include "WrapperFeature.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	/*!
		\brief A slider bar with two end handles that binds to a number range, given a minimum and a maximum.
	*/
	class RangeSlider :
		public WrapperFeature<std::pair<double, double>, SliderBase>
	{
		public:
			RangeSlider();
			RangeSlider(const Utils::Text::utf8 &name);
			RangeSlider(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<std::pair<double, double>>> &source);
			RangeSlider(const std::shared_ptr<Sources::Source<std::pair<double, double>>> &source);

			RangeSlider
			(
				const std::shared_ptr<Sources::Source<std::pair<double, double>>> &source,
				const std::shared_ptr<Sources::Source<double>> &minimumSource,
				const std::shared_ptr<Sources::Source<double>> &maximumSource,
				Flow::ContentDirection direction
			);

			RangeSlider
			(
				const Utils::Text::utf8 &name,
				const std::shared_ptr<Sources::Source<std::pair<double, double>>> &source,
				Flow::ContentDirection direction
			);

			RangeSlider
			(
				const Utils::Text::utf8 &name,
				const std::shared_ptr<Sources::Source<std::pair<double, double>>> &source,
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
		private:
			boost::signals2::connection mInnerTickGrabbedConnection;
			boost::signals2::connection mInnerSegmentGrabbedConnection;

			std::shared_ptr<Widgets::detail::SliderEndHandle> mHandleLower;
			std::shared_ptr<Widgets::detail::SliderEndHandle> mHandleUpper;
			std::shared_ptr<Widgets::detail::SliderMidHandle> mFilling;

			// Primary aligned, not directed
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E Pa(const V &vec) const;
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E &Pa(V &vec) const;

			// TODO: void HandleTickPoked(const std::shared_ptr<Widgets::detail::SliderTrackTick> &tick, const std::shared_ptr<Gestures::Poke> &poke);
			// TODO: void HandleSegmentPoked(const std::shared_ptr<Widgets::detail::SliderTrackSegment> &segment, const std::shared_ptr<Gestures::Poke> &poke);
	};

	template <typename V, typename E>
	E RangeSlider::Pa(const V &vec) const
	{
		switch (GetDirection().GetOrientation(GetFlow()))
		{
			case Flow::ContentOrientation::Horizontal:
			case Flow::ContentOrientation::Auto:
				return boost::qvm::X(vec);
			case Flow::ContentOrientation::Vertical:
				return boost::qvm::Y(vec);
		}
	}

	template <typename V, typename E>
	E &RangeSlider::Pa(V &vec) const
	{
		switch (GetDirection().GetOrientation(GetFlow()))
		{
			case Flow::ContentOrientation::Horizontal:
			case Flow::ContentOrientation::Auto:
				return boost::qvm::X(vec);
			case Flow::ContentOrientation::Vertical:
				return boost::qvm::Y(vec);
		}
	}
}
}
}
}

#endif
