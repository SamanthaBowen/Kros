#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderBar.hpp"
#include "detail/SliderHandle.hpp"
#include "detail/SliderTrackSegment.hpp"
#include "detail/SliderTrackTick.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::detail;
using namespace Unicorn::Xr::Widgets::Features::Sources;

SliderBar::SliderBar() :
	SliderBar("Unnamed Slider Bar")
{
}

SliderBar::SliderBar(const utf8 &name) :
	SliderBar(name, make_shared<StorageSource<double>>(0.0))
{
}

SliderBar::SliderBar(const utf8 &name, const shared_ptr<Source<double>> &source) :
	Feature(name, source),
	mDirectionSource(ContentDirection::Next),
	mMinimumSource(make_shared<StorageSource<double>>(0.0)),
	mMaximumSource(make_shared<StorageSource<double>>(1.0)),
	mHandle(AddChild(yield_shared(new SliderHandle()))),
	mTrackStart(AddChild(yield_shared(new Plane(true)))),
	mTrackEnd(AddChild(yield_shared(new Plane(true)))),
	mTrackTickStart(AddChild(yield_shared(new SliderTrackTick()))),
	mTrackTickEnd(AddChild(yield_shared(new SliderTrackTick())))
{
	mDirectionSource.AddValueChangedHandler(bind(&SliderBar::UpdateDirection, this));

	auto minOrMaxChangedHandler = bind(&SliderBar::HandleMinOrMaxChanged, this);

	mMinimumSource.AddValueChangedHandler(minOrMaxChangedHandler);
	mMaximumSource.AddValueChangedHandler(minOrMaxChangedHandler);

	UpdateTrack();
}

ContentDirection SliderBar::GetDirection() const
{
	return mDirectionSource.GetValue();
}

void SliderBar::SetDirection(const ContentDirection &direction)
{
	mDirectionSource.SetValue(direction);
}

shared_ptr<Source<ContentDirection>> SliderBar::GetDirectionSource() const
{
	return mDirectionSource.GetInnerSource();
}

void SliderBar::SetDirectionSource(const shared_ptr<Source<ContentDirection>> &directionSource)
{
	mDirectionSource.SetInnerSource(directionSource);
}

double SliderBar::GetMinimum() const
{
	return mMinimumSource.GetValue();
}

void SliderBar::SetMinimum(double minimum)
{
	mMinimumSource.SetValue(minimum);
}

shared_ptr<Source<double>> SliderBar::GetMinimumSource() const
{
	return mMinimumSource.GetInnerSource();
}

void SliderBar::SetMinimumSource(const std::shared_ptr<Source<double>> &minimumSource)
{
	mMinimumSource.SetInnerSource(minimumSource);
}

double SliderBar::GetMaximum() const
{
	return mMaximumSource.GetValue();
}

void SliderBar::SetMaximum(double maximum)
{
	mMaximumSource.SetValue(maximum);
}

shared_ptr<Source<double>> SliderBar::GetMaximumSource() const
{
	return mMaximumSource.GetInnerSource();
}

void SliderBar::SetMaximumSource(const std::shared_ptr<Source<double>> &maximumSource)
{
	mMaximumSource.SetInnerSource(maximumSource);
}

void SliderBar::HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow)
{
	UpdateDirection();
}

void SliderBar::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
{
	UpdateTrackArrangement();
}

void SliderBar::HandleThemeChanged()
{
	UpdateTrackEnds();
	UpdateTrackArrangement();
}

void SliderBar::HandleValueChanged(boost::optional<const double &> oldValue, boost::optional<const double &> newValue)
{
	UpdateSliderHandlePose();
}

void SliderBar::HandleMinOrMaxChanged()
{
	UpdateTrackArrangement();
	UpdateSliderHandlePose();
}

void SliderBar::UpdateSliderHandlePose()
{
	double min = GetMinimum();
	double ratio = (GetValue() - min)/(GetMaximum() - min);

	mHandle->SetPosition((1.0 - ratio) * mTrackTickStart->GetPosition() + ratio * mTrackTickEnd->GetPosition());
}

void SliderBar::UpdateDirection()
{
	ContentOrientation orientation = GetDirection().GetOrientation(GetFlow());

	mHandle->SetFlowOrientation(orientation);

	for (auto &&segment : mTrackSegments)
		segment->SetFlowOrientation(orientation);

	mTrackTickStart->SetFlowOrientation(orientation);

	for (auto &&tick : mTrackTicksExtra)
		tick.second->SetFlowOrientation(orientation);

	mTrackTickEnd->SetFlowOrientation(orientation);

	UpdateTrackEnds();
	UpdateTrackArrangement();
	UpdateSliderHandlePose();
}

void SliderBar::UpdateTrackEnds()
{
	auto &&theme = GetTheme();
	double thickness = theme->GetSliderTrackThickness();

	mTrackStart->SetSize({thickness, thickness, 0});
	mTrackEnd->SetSize({thickness, thickness, 0});

	// TODO: This should be based on ContentDirection, not ContentOrientation.

	ContentOrientation orientation = GetDirection().GetOrientation(GetFlow());
	const double tauDiv4 = acos(0.0);

	switch (orientation)
	{
		case ContentOrientation::Horizontal:
		default:
			mTrackStart->SetOrientation(roty_quat(tauDiv4));
			mTrackEnd->SetOrientation(roty_quat(-tauDiv4));
			break;
		case ContentOrientation::Vertical:
			mTrackStart->SetOrientation(rotx_quat(tauDiv4));
			mTrackEnd->SetOrientation(rotx_quat(-tauDiv4));
			break;
	}
}

void SliderBar::UpdateTrack()
{
	ContentOrientation orientation = GetDirection().GetOrientation(GetFlow());

	for (auto &&segment : mTrackSegments)
		RemoveChild(segment);

	mTrackSegments.clear();

	for (auto &&tick : mTrackTicksExtra)
		RemoveChild(tick.second);

	mTrackTicksExtra.clear();

	// TODO: Create extra ticks.

	// ticks count = 1 (start tick) + extra ticks count + 1 (end tick) = extra ticks count + 2
	// segment count = ticks count - 1 = extra ticks count + 1
	for (size_t i = 0; i < mTrackTicksExtra.size() + 1; ++i)
		mTrackSegments.push_back(AddChild(yield_shared(new SliderTrackSegment(orientation))));

	UpdateTrackArrangement();
}

static inline vec<double, 3> cwise_product(const vec<double, 3> &a, const vec<double, 3> &b)
{
	return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
}

static inline double cwise_product_sum(const vec<double, 3> &a, const vec<double, 3> &b)
{
	return X(a) * X(b) + Y(a) * Y(b) + Z(a) * Z(b);
}

void SliderBar::UpdateTrackArrangement()
{
	// TODO: Optimize

	double min = GetMinimum();
	double max = GetMaximum();

	const auto dir = GetDirection().GetPhysicalDirection(GetFlow());
	const auto spanHalf = (GetSize() - mHandle->GetSize())/2;
	const auto tickWidth = GetTheme()->GetSliderTrackTickThickness();

	mTrackStart->SetPosition(cwise_product(-dir, spanHalf));
	mTrackEnd->SetPosition(cwise_product(dir, spanHalf));

	size_t segIndex = 0;
	vec<double, 3> segStart;

	mTrackTickStart->SetWidth(tickWidth);
	mTrackTickStart->SetPosition(mTrackStart->GetPosition() + cwise_product(dir, mTrackTickStart->GetSize()/2));
	mTrackTickEnd->SetWidth(tickWidth);
	mTrackTickEnd->SetPosition(mTrackEnd->GetPosition() - cwise_product(dir, mTrackTickEnd->GetSize()/2));

	segStart = mTrackTickStart->GetPosition() + cwise_product(dir, mTrackTickStart->GetSize()/2);

	for (auto &&extraTickPair : mTrackTicksExtra)
	{
		auto &&extraTick = extraTickPair.second;

		double ratio = (extraTickPair.first - min)/(max - min);
		extraTick->SetWidth(tickWidth);
		extraTick->SetPosition((1.0 - ratio) * mTrackTickStart->GetPosition() + ratio * mTrackTickEnd->GetPosition());

		double length = abs(cwise_product_sum(dir, extraTick->GetPosition() - segStart)) - cwise_product_sum(dir, extraTick->GetSize())/2;
		mTrackSegments[segIndex]->SetLength(length);
		mTrackSegments[segIndex]->SetPosition(segStart + length/2 * dir);

		++segIndex;
		segStart = extraTickPair.second->GetPosition() + cwise_product(dir, extraTickPair.second->GetSize()/2);
	}

	double length = abs(cwise_product_sum(dir, mTrackTickEnd->GetPosition() - segStart)) - cwise_product_sum(dir, mTrackTickEnd->GetSize())/2;
	mTrackSegments[segIndex]->SetLength(length);
	mTrackSegments[segIndex]->SetPosition(segStart + length/2 * dir);
}
