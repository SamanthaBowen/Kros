#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderBase.hpp"

#include <limits>

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail;

// TODO: Overhaul Passing Grabs from one Widget to another.

SliderBase::SliderBase(Layout::Direction direction) :
	SliderBase("Slider Base", direction)
{
}

SliderBase::SliderBase(const utf8 &name, Layout::Direction direction) :
	SliderBase
	(
		name,
		make_shared<StorageSource<double>>(0.0),
		make_shared<StorageSource<double>>(1.0),
		direction
	)
{
}

SliderBase::SliderBase
(
	const shared_ptr<Source<double>> &minimumSource,
	const shared_ptr<Source<double>> &maximumSource,
	Layout::Direction direction
) :
	SliderBase("Slider Base", minimumSource, maximumSource, direction)
{
}

SliderBase::SliderBase
(
	const utf8 &name,
	const shared_ptr<Source<double>> &minimumSource,
	const shared_ptr<Source<double>> &maximumSource,
	Layout::Direction direction
) :
	Widget(name),
	mDirectionSource(direction),
	mMinimumSource(minimumSource),
	mMaximumSource(maximumSource),
	mSnapsToTicksSource(make_shared<StorageSource<bool>>(false)),
	mTrackStart(AddChildUnowned(make_unique<Plane>(true))),
	mTrackEnd(AddChildUnowned(make_unique<Plane>(true))),
	mTrackTickStart(AddChildUnowned(make_unique<SliderTrackTick>())),
	mTrackTickEnd(AddChildUnowned(make_unique<SliderTrackTick>()))
{
	mDirectionSource.AddValueChangedHandler(bind(&SliderBase::UpdateDirection, this));

	auto minOrMaxChangedHandler = bind(&SliderBase::HandleMinOrMaxChanged, this);

	mMinimumSource.AddValueChangedHandler(minOrMaxChangedHandler);
	mMaximumSource.AddValueChangedHandler(minOrMaxChangedHandler);
	mSnapsToTicksSource.AddValueChangedHandler(bind(&SliderBase::HandleSnapsToTicksChanged, this));

	/* TODO:
	const auto handleTickPoked = &SliderBase::HandleTickPoked;

	mTrackTickStart->mPokedStarted.connect(bind(handleTickPoked, this, mTrackTickStart.get(), _1));
	mTrackTickEnd->mPokedStarted.connect(bind(handleTickPoked, this, mTrackTickEnd.get(), _1));
	*/

	UpdateTrack();
}

Layout::Direction SliderBase::GetDirection() const
{
	return mDirectionSource.GetValue();
}

void SliderBase::SetDirection(const Layout::Direction &direction)
{
	mDirectionSource.SetValue(direction);
}

shared_ptr<Source<Layout::Direction>> SliderBase::GetDirectionSource() const
{
	return mDirectionSource.GetInnerSource();
}

void SliderBase::SetDirectionSource(const shared_ptr<Source<Layout::Direction>> &directionSource)
{
	mDirectionSource.SetInnerSource(directionSource);
}

double SliderBase::GetMinimum() const
{
	return mMinimumSource.GetValue();
}

void SliderBase::SetMinimum(double minimum)
{
	mMinimumSource.SetValue(minimum);
}

shared_ptr<Source<double>> SliderBase::GetMinimumSource() const
{
	return mMinimumSource.GetInnerSource();
}

void SliderBase::SetMinimumSource(const std::shared_ptr<Source<double>> &minimumSource)
{
	mMinimumSource.SetInnerSource(minimumSource);
}

double SliderBase::GetMaximum() const
{
	return mMaximumSource.GetValue();
}

void SliderBase::SetMaximum(double maximum)
{
	mMaximumSource.SetValue(maximum);
}

shared_ptr<Source<double>> SliderBase::GetMaximumSource() const
{
	return mMaximumSource.GetInnerSource();
}

void SliderBase::SetMaximumSource(const std::shared_ptr<Source<double>> &maximumSource)
{
	mMaximumSource.SetInnerSource(maximumSource);
}

double SliderBase::GetMinimumNocrash() const
{
	if (auto minimum = mMinimumSource.TryGetValue())
		return *minimum;
	else
		return 0;
}

double SliderBase::GetMaximumNocrash() const
{
	if (auto maximum = mMaximumSource.TryGetValue())
		return *maximum;
	else
		return 0;
}

bool SliderBase::GetSnapsToTicks() const
{
	return mSnapsToTicksSource.GetValue();
}

void SliderBase::SetSnapsToTicks(bool snapsToTicks)
{
	mSnapsToTicksSource.SetValue(snapsToTicks);
}

shared_ptr<Source<bool>> SliderBase::GetSnapsToTicksSource() const
{
	return mSnapsToTicksSource.GetInnerSource();
}

void SliderBase::SetSnapsToTicksSource(const std::shared_ptr<Source<bool>> &snapsToTicksSource)
{
	mSnapsToTicksSource.SetInnerSource(snapsToTicksSource);
}

SliderEndHandle *SliderBase::CreateEndHandle
(
	shared_ptr<Source<double>> valueSource,
	shared_ptr<Source<pair<double, double>>> boundsSource
)
{
	auto handleUptr = AddChildUnowned(make_unique<SliderEndHandle>(move(valueSource), move(boundsSource)));
	const auto handle = handleUptr.get();

	mEndHandles.push_back(move(handleUptr));

	handle->SetAxis(GetDirection().GetPhysicalDirection(GetLayoutFlow()).Axis);
	handle->AddPoseChangedHandler(bind(&SliderBase::HandleEndHandleMoved, this, handle, _1, _2));
	handle->mWrapperSource.AddValueChangedHandler(bind(&SliderBase::HandleEndHandleValueChanged, this, handle, _1, _2));
	handle->mGrabDetached.connect(bind(&SliderBase::HandleEndHandleReleased, this, handle));

	return handle;
}

SliderMidHandle *SliderBase::CreateMidHandle
(
	shared_ptr<Source<pair<double, double>>> valueSource,
	shared_ptr<Source<pair<double, double>>> boundsSource
)
{
	auto handleUptr = AddChildUnowned(make_unique<SliderMidHandle>(move(valueSource), move(boundsSource)));
	const auto handle = handleUptr.get();

	mMidHandles.push_back(move(handleUptr));

	handle->SetAxis(GetDirection().GetPhysicalDirection(GetLayoutFlow()).Axis);
	handle->AddPoseChangedHandler(bind(&SliderBase::HandleMidHandleMoved, this, handle, _1, _2));
	handle->mWrapperSource.AddValueChangedHandler(bind(&SliderBase::HandleMidHandleValueChanged, this, handle, _1, _2));
	handle->mGrabDetached.connect(bind(&SliderBase::HandleMidHandleReleased, this, handle));

	return handle;
}

Length SliderBase::MapValueToPa(double value) const
{
	const double min = GetMinimumNocrash();
	const double max = GetMaximumNocrash();

	double ratio;

	if ((max - min) != 0.0)
		ratio = (value - min)/(max - min);
	else
		ratio = 0;

	return
		(1.0 - ratio) * Pa(mTrackTickStart->GetPosition()) +
		ratio * Pa(mTrackTickEnd->GetPosition());
}

double SliderBase::SnapValueToNearestTick(double value)
{
	// TODO: Should this function snap regardless of SnapsToTicks's current value?

	if (GetSnapsToTicks())
	{
		double minVal = GetMinimumNocrash();
		double maxVal = GetMaximumNocrash();

		auto lowerItr = mTrackTicksExtra.lower_bound(value);
		auto upperItr = mTrackTicksExtra.upper_bound(value);

		pair<double, SliderTrackTick*> lower;
		pair<double, SliderTrackTick*> upper;

		if (lowerItr != mTrackTicksExtra.end())
			--lowerItr;

		if (lowerItr != mTrackTicksExtra.end())
			lower = { lowerItr->first, lowerItr->second.get() };
		else
			lower = make_pair(minVal, mTrackTickStart.get());

		if (upperItr != mTrackTicksExtra.end())
			upper = { upperItr->first, upperItr->second.get() };
		else
			upper = make_pair(maxVal, mTrackTickEnd.get());

		double breakingPoint = (lower.first + upper.first)/2;

		if (value < breakingPoint)
			return lower.first;
		else
			return upper.first;
	}
	else
		return value;
}

pair<double, double> SliderBase::SnapValueToNearestTick(pair<double, double> value)
{
	return { SnapValueToNearestTick(value.first), SnapValueToNearestTick(value.second) };
}

void SliderBase::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateDirection();
}

void SliderBase::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateTrackArrangement();
}

void SliderBase::HandleThemeChanged()
{
	UpdateSizeConstraints();
	UpdateThicknesses();
	UpdateTrackArrangement();
	
	const auto translucentMaterial = GetTheme()->GetMaterial(Material::Translucent);
	
	mTrackStart->SetMaterial(translucentMaterial);
	mTrackEnd->SetMaterial(translucentMaterial);
}

void SliderBase::HandleEndHandleValueChanged(SliderEndHandle *handle, optional<double> oldValue, optional<double> newValue)
{
	UpdateHandleArrangement(handle);
}

void SliderBase::HandleMidHandleValueChanged
(
	SliderMidHandle *handle,
	optional<pair<double, double>> oldValue,
	optional<pair<double, double>> newValue
)
{
	UpdateHandleArrangement(handle);
}

void SliderBase::HandleEndHandleBoundsChanged
(
	SliderEndHandle *handle,
	optional<pair<double, double>> oldValue,
	optional<pair<double, double>> newValue
)
{
	UpdateHandleArrangement(handle);
}

void SliderBase::HandleMidHandleBoundsChanged
(
	SliderMidHandle *handle,
	optional<pair<double, double>> oldValue,
	optional<pair<double, double>> newValue
)
{
	UpdateHandleArrangement(handle);
}

void SliderBase::HandleMinOrMaxChanged()
{
	UpdateTrackArrangement();
}

void SliderBase::HandleSnapsToTicksChanged()
{
	// TODO: This whole class does a poor job handling readonly sources. Fix it.

	if (GetSnapsToTicks())
	{
		for (const auto &handle : mEndHandles)
			handle->SetValue(SnapValueToNearestTick(handle->GetValue()));

		for (const auto &handle : mMidHandles)
			handle->SetValue(SnapValueToNearestTick(handle->GetValue()));
	}
}

void SliderBase::HandleEndHandleMoved(SliderEndHandle *handle, const Pose &oldPose, const Pose &newPose)
{
	if (handle->GetIsGrabbed() && (oldPose != newPose))
	{
		auto minPa = Pa(mTrackTickStart->GetPosition());
		auto rangePa = Pa(mTrackTickEnd->GetPosition()) - minPa;
		double ratio = (Pa(handle->GetPosition()) - minPa)/rangePa;
		double minVal = GetMinimum();
		double value = ratio * (GetMaximum() - minVal) + minVal;

		// TODO: Should SnapValueToNearestTick snap regardless of SnapsToTicks's current value?
		handle->SetValue(SnapValueToNearestTick(value));
	}
}

void SliderBase::HandleEndHandleReleased(SliderEndHandle *handle)
{
	if (GetSnapsToTicks())
	{
		handle->SetValue(SnapValueToNearestTick(handle->GetValue()));

		UpdateHandleArrangement(handle);
	}
}

void SliderBase::HandleMidHandleMoved(SliderMidHandle *handle, const Pose &oldPose, const Pose &newPose)
{
	if (handle->GetIsGrabbed() && (oldPose != newPose))
	{
		auto minPa = Pa(mTrackTickStart->GetPosition());
		auto rangePa = Pa(mTrackTickEnd->GetPosition()) - minPa;
		const double minVal = GetMinimum();
		const double maxVal = GetMaximum();

		const double lowerRatio = (Pa(handle->GetPosition() - handle->GetSize()/2) - minPa)/rangePa;
		const double upperRatio = (Pa(handle->GetPosition() + handle->GetSize()/2) - minPa)/rangePa;

		double lowerValue = lowerRatio * (maxVal - minVal) + minVal;
		double upperValue = upperRatio * (maxVal - minVal) + minVal;

		// TODO: Should SnapValueToNearestTick snap regardless of SnapsToTicks's current value?
		handle->SetValue(SnapValueToNearestTick({lowerValue, upperValue}));
	}
}

void SliderBase::HandleMidHandleReleased(SliderMidHandle *handle)
{
	if (GetSnapsToTicks())
	{
		handle->SetValue(SnapValueToNearestTick(handle->GetValue()));

		UpdateHandleArrangement(handle);
	}
}

/* TODO:
void SliderBase::HandleTickPoked(SliderTrackTick *tick, const shared_ptr<Poke> &poke)
{
	mTickPoked(static_pointer_cast<SliderTrackTick>(tick->shared_from_this()), poke);
}

void SliderBase::HandleSegmentPoked(SliderTrackSegment *segment, const shared_ptr<Poke> &poke)
{
	mSegmentPoked(static_pointer_cast<SliderTrackSegment>(segment->shared_from_this()), poke);
}
*/

void SliderBase::UpdateSizeConstraints()
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	auto &&theme = GetTheme();
	const auto &flow = GetLayoutFlow();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();
	Layout::Axis axis = GetDirection().GetPhysicalDirection(GetLayoutFlow()).Axis;

	SizeConstraints sizeConstraints;

	switch (axis)
	{
		case Layout::Axis::X:
			sizeConstraints.Minimum = { zeroLength, height, depth };
			sizeConstraints.Maximum = { infLength, height, depth };
			sizeConstraints.Preferred = { 4 * height, height, depth };
			break;
		case Layout::Axis::Y:
			sizeConstraints.Minimum = { height, zeroLength, depth };
			sizeConstraints.Maximum = { height, infLength, depth };
			sizeConstraints.Preferred = { height, 4 * height, depth };
			break;
		case Layout::Axis::Z:
			switch (flow.Orientation)
			{
				case Layout::Orientation::Horizontal:
					sizeConstraints.Minimum = { depth, height, zeroLength };
					sizeConstraints.Maximum = { depth, height, infLength };
					sizeConstraints.Preferred = { depth, height, 4 * height };
					break;
				case Layout::Orientation::Vertical:
					sizeConstraints.Minimum = { height, depth, zeroLength };
					sizeConstraints.Maximum = { height, depth, infLength };
					sizeConstraints.Preferred = { height, depth, 4 * height };
					break;
				case Layout::Orientation::Auto:
					throw logic_error("Internal Unicorn Error: Calculated Flow has Auto Orientation");
			}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Not Physical Axis");
	}

	SetSizeConstraints(sizeConstraints);
}

void SliderBase::UpdateTrack()
{
	Layout::Axis axis = GetDirection().GetPhysicalDirection(GetLayoutFlow()).Axis;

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
		auto segment = AddChildUnowned(make_unique<SliderTrackSegment>(axis));

		// TODO: segment->mPokeStarted.connect(bind(&SliderBase::HandleSegmentPoked, this, segment.get(), _1));

		mTrackSegments.push_back(move(segment));
	}

	UpdateDirection();
}

void SliderBase::UpdateDirection()
{
	Layout::Axis axis = GetDirection().GetPhysicalDirection(GetLayoutFlow()).Axis;

	for (const auto &handle : mEndHandles)
		handle->SetAxis(axis);

	for (const auto &handle : mMidHandles)
		handle->SetAxis(axis);

	for (const auto &segment : mTrackSegments)
		segment->SetAxis(axis);

	mTrackTickStart->SetAxis(axis);

	for (const auto &tick : mTrackTicksExtra)
		tick.second->SetAxis(axis);

	mTrackTickEnd->SetAxis(axis);

	UpdateSizeConstraints();
	UpdateThicknesses();
	UpdateTrackArrangement();
}

void SliderBase::UpdateThicknesses()
{
	auto &&theme = GetTheme();
	const auto &flow = GetLayoutFlow();
	auto thickness = theme->GetSliderTrackThickness();

	mTrackStart->SetSize({thickness, thickness});
	mTrackEnd->SetSize({thickness, thickness});

	// TODO: This should be based on Layout::Direction, not Layout::Axis?

	Layout::Axis axis = GetDirection().GetPhysicalDirection(flow).Axis;
	const double tauDiv4 = acos(0.0);

	switch (axis)
	{
		case Layout::Axis::X:
			mTrackStart->SetOrientation(roty_quat(tauDiv4));
			mTrackEnd->SetOrientation(roty_quat(-tauDiv4));
			break;
		case Layout::Axis::Y:
			mTrackStart->SetOrientation(rotx_quat(tauDiv4));
			mTrackEnd->SetOrientation(rotx_quat(-tauDiv4));
			break;
		case Layout::Axis::Z:
			mTrackStart->SetOrientation(identity_quat<double>());

			switch(flow.Orientation)
			{
				case Layout::Orientation::Horizontal:
					mTrackEnd->SetOrientation(roty_quat(2*tauDiv4));
					break;
				case Layout::Orientation::Vertical:
					mTrackEnd->SetOrientation(rotx_quat(2*tauDiv4));
					break;
				default:
					throw logic_error("Internal Unicorn Error: Calculated Flow with Auto Orientation");
			}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Not Physical-Axis");
	}
}

namespace
{
	template <typename L, typename R>
	inline vec<decltype(declval<L>() * declval<R>()), 3> cwise_product(const vec<L, 3> &a, const vec<R, 3> &b)
	{
		return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
	}

	template <typename L, typename R>
	inline auto cwise_product_sum(const vec<L, 3> &a, const vec<R, 3> &b)
	{
		return X(a) * X(b) + Y(a) * Y(b) + Z(a) * Z(b);
	}
}

void SliderBase::UpdateTrackArrangement()
{
	// TODO: Optimize

	auto theme = GetTheme();
	const auto &flow = GetLayoutFlow();

	auto handleLogicalSize =
		vec<Length, 3>
		{
			theme->GetSliderHandleThickness(),
			theme->GetSliderHandleHeight(),
			theme->GetSliderHandleDepth()
		};

	auto handlePhysicalSize = flow.FromLogicalToPhysicalSizeVec(handleLogicalSize);

	double minVal = GetMinimumNocrash();
	double maxVal = GetMaximumNocrash();

	const auto dir = GetDirection().GetUnitVec(GetLayoutFlow());
	const auto spanHalf = (GetSize() - handlePhysicalSize)/2;
	const auto tickWidth = GetTheme()->GetSliderTrackTickThickness();

	mTrackStart->SetPosition(cwise_product(-dir, spanHalf));
	mTrackEnd->SetPosition(cwise_product(dir, spanHalf));

	size_t segIndex = 0;

	mTrackTickStart->SetWidth(tickWidth);
	mTrackTickStart->SetPosition(mTrackStart->GetPosition() + cwise_product(dir, mTrackTickStart->GetSize()/2));
	mTrackTickEnd->SetWidth(tickWidth);
	mTrackTickEnd->SetPosition(mTrackEnd->GetPosition() - cwise_product(dir, mTrackTickEnd->GetSize()/2));

	for (const auto &handle : mEndHandles)
	{
		handle->SetMinPa(min(Pa(mTrackTickStart->GetPosition()), Pa(mTrackTickEnd->GetPosition())));
		handle->SetMaxPa(max(Pa(mTrackTickStart->GetPosition()), Pa(mTrackTickEnd->GetPosition())));
	}

	auto segStart = mTrackTickStart->GetPosition() + cwise_product(dir, mTrackTickStart->GetSize()/2);

	for (auto &&extraTickPair : mTrackTicksExtra)
	{
		auto &&extraTick = extraTickPair.second;

		double ratio = (extraTickPair.first - minVal)/(maxVal - minVal);
		extraTick->SetWidth(tickWidth);
		extraTick->SetPosition((1.0 - ratio) * mTrackTickStart->GetPosition() + ratio * mTrackTickEnd->GetPosition());

		auto length = abs(cwise_product_sum(dir, extraTick->GetPosition() - segStart)) - cwise_product_sum(dir, extraTick->GetSize())/2;
		mTrackSegments[segIndex]->SetLength(length);
		mTrackSegments[segIndex]->SetPosition(segStart + length/2 * dir);

		++segIndex;
		segStart = extraTickPair.second->GetPosition() + cwise_product(dir, extraTickPair.second->GetSize()/2);
	}

	auto length = abs(cwise_product_sum(dir, mTrackTickEnd->GetPosition() - segStart)) - cwise_product_sum(dir, mTrackTickEnd->GetSize())/2;
	mTrackSegments[segIndex]->SetLength(length);
	mTrackSegments[segIndex]->SetPosition(segStart + length/2 * dir);

	for (const auto &handle : mEndHandles)
		UpdateHandleArrangement(handle.get());

	for (const auto &handle : mMidHandles)
		UpdateHandleArrangement(handle.get());
}

void SliderBase::UpdateHandleArrangement(SliderEndHandle *handle)
{
	if (!handle->GetIsGrabbed())
		handle->SetPosition(MapValueToPa(handle->GetValueNocrash()) * GetPrimaryAxis());

	handle->SetMinPa(MapValueToPa(handle->GetMinimumNocrash()));
	handle->SetMaxPa(MapValueToPa(handle->GetMaximumNocrash()));
}

void SliderBase::UpdateHandleArrangement(SliderMidHandle *handle)
{
	const auto handleSizeHalf = handle->GetSize()/2;

	if (!handle->GetIsGrabbed())
	{
		const auto value = handle->GetValueNocrash();

		const auto lowerPa = MapValueToPa(value.first);
		const auto upperPa = MapValueToPa(value.second);

		const auto midPa = (lowerPa + upperPa)/2;

		handle->SetPosition(midPa * GetPrimaryAxis());
		handle->SetLength(abs(upperPa - lowerPa));
	}

	const auto minValPa = MapValueToPa(handle->GetMinimumNocrash());
	const auto maxValPa = MapValueToPa(handle->GetMaximumNocrash());

	handle->SetMinPa(min(minValPa, maxValPa) + Pa(handleSizeHalf));
	handle->SetMaxPa(max(minValPa, maxValPa) - Pa(handleSizeHalf));
}

vec<double, 3> SliderBase::GetPrimaryAxis() const
{
	return mDirectionSource.GetValue().GetPositiveUnitVec(GetLayoutFlow());
}
