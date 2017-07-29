#ifndef Unicorn_Xr_Widgets_Features_SliderBar_hpp
#define Unicorn_Xr_Widgets_Features_SliderBar_hpp

#include <map>
#include <vector>

#include "Feature.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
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

	class SliderBar :
		public Feature<double>
	{
		public:
			SliderBar();
			SliderBar(const Utils::Text::utf8 &name);
			SliderBar(const Utils::Text::utf8 &name, const std::shared_ptr<Source<double>> &source);

			Flow::ContentDirection GetDirection() const;
			void SetDirection(const Flow::ContentDirection &direction);
			std::shared_ptr<Source<Flow::ContentDirection>> GetDirectionSource() const;
			void SetDirectionSource(const std::shared_ptr<Source<Flow::ContentDirection>> &directionSource);

			double GetMinimum() const;
			void SetMinimum(double minimum);
			std::shared_ptr<Source<double>> GetMinimumSource() const;
			void SetMinimumSource(const std::shared_ptr<Source<double>> &minimumSource);

			double GetMaximum() const;
			void SetMaximum(double maximum);
			std::shared_ptr<Source<double>> GetMaximumSource() const;
			void SetMaximumSource(const std::shared_ptr<Source<double>> &maximumSource);
		private:
			Sources::WrapperSource<Flow::ContentDirection> mDirectionSource;
			Sources::WrapperSource<double> mMinimumSource;
			Sources::WrapperSource<double> mMaximumSource;

			std::shared_ptr<detail::SliderHandle> mHandle;
			std::shared_ptr<Parts::Plane> mTrackStart;
			std::shared_ptr<Parts::Plane> mTrackEnd;
			std::vector<std::shared_ptr<detail::SliderTrackSegment>> mTrackSegments;
			std::shared_ptr<detail::SliderTrackTick> mTrackTickStart;
			std::shared_ptr<detail::SliderTrackTick> mTrackTickEnd;
			std::map<double, std::shared_ptr<detail::SliderTrackTick>> mTrackTicksExtra;

			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			virtual void HandleThemeChanged() override;
			virtual void HandleValueChanged(boost::optional<const double &> oldValue, boost::optional<const double &> newValue) override;
			void HandleMinOrMaxChanged();

			void UpdateSliderHandlePose();
			void UpdateDirection();
			void UpdateTrackEnds();
			void UpdateTrack();
			void UpdateTrackArrangement();
	};
}
}
}
}

#endif
