#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderBar.hpp"

#include <limits>
#include "detail/SliderHandle.hpp"
#include "detail/SliderTrackSegment.hpp"
#include "detail/SliderTrackTick.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::detail;

// TODO: Disable Handle when Source is read-only.
// TODO: Remove handle when Source is unreadable.
// TODO: Overhaul Passing Grabs from one Widget to another.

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
	mSnapsToTicksSource(make_shared<StorageSource<bool>>(false)),
	mHandle(AddChild(yield_shared(new SliderHandle()))),
	mTrackStart(AddChild(yield_shared(new Plane(true)))),
	mTrackEnd(AddChild(yield_shared(new Plane(true)))),
	mTrackTickStart(AddChild(yield_shared(new SliderTrackTick()))),
	mTrackTickEnd(AddChild(yield_shared(new SliderTrackTick()))),
	mFilling(AddChild(yield_shared(new Cube())))
{
	mDirectionSource.AddValueChangedHandler(bind(&SliderBar::UpdateDirection, this));

	auto minOrMaxChangedHandler = bind(&SliderBar::HandleMinOrMaxChanged, this);

	mMinimumSource.AddValueChangedHandler(minOrMaxChangedHandler);
	mMaximumSource.AddValueChangedHandler(minOrMaxChangedHandler);
	mSnapsToTicksSource.AddValueChangedHandler(bind(&SliderBar::HandleSnapsToTicksChanged, this));

	mHandle->AddPoseChangedHandler(bind(&SliderBar::HandleSliderHandleMoved, this, _1, _2));
	mHandle->mGrabDetached.connect(bind(&SliderBar::HandleSliderHandleReleased, this));

	mTrackTickStart->mGrabStarted.connect(bind(&SliderBar::HandleTickGrabbed, this, mTrackTickStart.get(), _1));
	mTrackTickEnd->mGrabStarted.connect(bind(&SliderBar::HandleTickGrabbed, this, mTrackTickEnd.get(), _1));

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

double SliderBar::GetValueNocrash() const
{
	if (auto value = TryGetValue())
		return *value;
	else
		return 0;
}

double SliderBar::GetMinimumNocrash() const
{
	if (auto minimum = mMinimumSource.TryGetValue())
		return *minimum;
	else
		return 0;
}

double SliderBar::GetMaximumNocrash() const
{
	if (auto maximum = mMaximumSource.TryGetValue())
		return *maximum;
	else
		return 0;
}

bool SliderBar::GetSnapsToTicks() const
{
	return mSnapsToTicksSource.GetValue();
}

void SliderBar::SetSnapsToTicks(bool snapsToTicks)
{
	mSnapsToTicksSource.SetValue(snapsToTicks);
}

shared_ptr<Source<bool>> SliderBar::GetSnapsToTicksSource() const
{
	return mSnapsToTicksSource.GetInnerSource();
}

void SliderBar::SetSnapsToTicksSource(const std::shared_ptr<Source<bool>> &snapsToTicksSource)
{
	mSnapsToTicksSource.SetInnerSource(snapsToTicksSource);
}

void SliderBar::HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow)
{
	UpdateDirection();
}

void SliderBar::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
{
	UpdateTrackArrangement();
	UpdateSliderHandlePose();
}

void SliderBar::HandleThemeChanged()
{
	UpdateSizeSpecs();
	UpdateTrackEnds();
	UpdateTrackArrangement();

	auto thickness = GetTheme()->GetSliderTrackFillingThickness();
	mFilling->SetSize({thickness, thickness, thickness});

	UpdateSliderHandlePose();
}

void SliderBar::HandleValueChanged(const optional<double> &oldValue, const optional<double> &newValue)
{
	UpdateSliderHandlePose();
}

void SliderBar::HandleMinOrMaxChanged()
{
	UpdateTrackArrangement();
	UpdateSliderHandlePose();
}

void SliderBar::HandleSnapsToTicksChanged()
{
	// TODO: This whole class does a poor job handling readonly sources. Fix it.

	if (GetSnapsToTicks())
		SetValue(SnapValueToNearestTick(GetValue()));
}

void SliderBar::HandleTickGrabbed(SliderTrackTick *tick, const shared_ptr<Grab> &grab)
{
	mHandle->SetPosition(tick->GetPosition());
	mHandle->AttachGrab(grab);
}

void SliderBar::HandleSliderHandleMoved(const Pose &oldPose, const Pose &newPose)
{
	if (mHandle->GetIsGrabbed() && (oldPose != newPose))
	{
		double minPa = Pa(mTrackTickStart->GetPosition());
		double rangePa = Pa(mTrackTickEnd->GetPosition()) - minPa;
		double ratio = (Pa(mHandle->GetPosition()) - minPa)/rangePa;
		double minVal = GetMinimum();
		double value = ratio * (GetMaximum() - minVal) + minVal;

		SetValue(SnapValueToNearestTick(value));
	}
}

void SliderBar::HandleSliderHandleReleased()
{
	if (GetSnapsToTicks())
		UpdateSliderHandlePose();
}

void SliderBar::UpdateSizeSpecs()
{
	const double inf = numeric_limits<double>::infinity();

	auto &&theme = GetTheme();
	double height = theme->GetSliderHandleHeight();
	double depth = theme->GetSliderHandleDepth();
	ContentOrientation orientation = GetDirection().GetOrientation(GetFlow());

	switch (orientation)
	{
		case ContentOrientation::Horizontal:
		case ContentOrientation::Auto:
			SetMinimumSize(0, height, depth);
			SetMaximumSize(inf, height, depth);
			SetPreferredSize(4 * height, height, depth);
			break;
		case ContentOrientation::Vertical:
			SetMinimumSize(height, 0, depth);
			SetMaximumSize(height, inf, depth);
			SetPreferredSize(height, 4 * height, depth);
			break;
	}
}

void SliderBar::UpdateSliderHandlePose()
{
	if (!mHandle->GetIsGrabbed())
	{
		double value = GetValueNocrash();
		double min = GetMinimumNocrash();
		double max = GetMaximumNocrash();

		double ratio;

		if ((max - min) != 0.0)
			ratio = (value - min)/(max - min);
		else
			ratio = 0;

		mHandle->SetPosition((1.0 - ratio) * mTrackTickStart->GetPosition() + ratio * mTrackTickEnd->GetPosition());
	}

	auto fillingPosition = mHandle->GetPosition();
	//Pa(fillingPosition) -= Pd(mHandle->GetSize())/2;
	fillingPosition = (fillingPosition + mTrackTickStart->GetPosition())/2;

	mFilling->SetPosition(fillingPosition);

	auto fillingSize = mFilling->GetSize();
	//Pa(fillingSize) = Pd(mHandle->GetPosition()) - Pd(mTrackTickStart->GetPosition()) - Pa(mHandle->GetSize())/2;
	Pa(fillingSize) = Pd(mHandle->GetPosition()) - Pd(mTrackTickStart->GetPosition());
	mFilling->SetSize(fillingSize);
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

	UpdateSizeSpecs();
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
	{
		auto segment = AddChild(yield_shared(new SliderTrackSegment(orientation)));

		segment->mGrabStarted.connect
		(
			[this](auto &&grab)
			{
				auto position = boost::qvm::vec<double, 3>{0.0, 0.0, 0.0};

				Pa(position) = Pa(grab->GetPose().RelativeTo(GetAbsolutePose()).Position);
				mHandle->SetPosition(position);
				mHandle->AttachGrab(grab);
			}
		);

		mTrackSegments.push_back(segment);
	}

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

	double minVal = GetMinimumNocrash();
	double maxVal = GetMaximumNocrash();

	const auto dir = GetDirection().GetPhysicalVector(GetFlow());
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

	mHandle->SetMinPa(min(Pa(mTrackTickStart->GetPosition()), Pa(mTrackTickEnd->GetPosition())));
	mHandle->SetMaxPa(max(Pa(mTrackTickStart->GetPosition()), Pa(mTrackTickEnd->GetPosition())));

	segStart = mTrackTickStart->GetPosition() + cwise_product(dir, mTrackTickStart->GetSize()/2);

	for (auto &&extraTickPair : mTrackTicksExtra)
	{
		auto &&extraTick = extraTickPair.second;

		double ratio = (extraTickPair.first - minVal)/(maxVal - minVal);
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

double SliderBar::SnapValueToNearestTick(double value)
{
	if (GetSnapsToTicks())
	{
		double minVal = GetMinimumNocrash();
		double maxVal = GetMaximumNocrash();

		auto lowerItr = mTrackTicksExtra.lower_bound(value);
		auto upperItr = mTrackTicksExtra.upper_bound(value);

		pair<double, std::shared_ptr<SliderTrackTick>> lower;
		pair<double, std::shared_ptr<SliderTrackTick>> upper;

		if (lowerItr != mTrackTicksExtra.end())
			--lowerItr;

		if (lowerItr != mTrackTicksExtra.end())
			lower = *lowerItr;
		else
			lower = make_pair(minVal, mTrackTickStart);

		if (upperItr != mTrackTicksExtra.end())
			upper = *upperItr;
		else
			upper = make_pair(maxVal, mTrackTickEnd);

		double breakingPoint = (lower.first + upper.first)/2;

		if (value < breakingPoint)
			return lower.first;
		else
			return upper.first;
	}
	else
		return value;
}
