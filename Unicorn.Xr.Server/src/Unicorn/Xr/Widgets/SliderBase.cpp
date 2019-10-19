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

SliderBase::SliderBase(DirectionSpec direction) :
	SliderBase("Slider Base", direction)
{
}

SliderBase::SliderBase(const utf8 &name, DirectionSpec direction) :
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
	DirectionSpec direction
) :
	SliderBase("Slider Base", minimumSource, maximumSource, direction)
{
}

SliderBase::SliderBase
(
	const utf8 &name,
	const shared_ptr<Source<double>> &minimumSource,
	const shared_ptr<Source<double>> &maximumSource,
	DirectionSpec direction
) :
	Widget(name),
	mDirectionSpecifiedSource(direction),
	mMinimumSource(minimumSource),
	mMaximumSource(maximumSource),
	mSnapsToTicksSource(make_shared<StorageSource<bool>>(false)),
	mTrackStart(AddChildUnowned(make_unique<Plane>(true))),
	mTrackEnd(AddChildUnowned(make_unique<Plane>(true))),
	mTrackTickStart(AddChildUnowned(make_unique<SliderTrackTick>())),
	mTrackTickEnd(AddChildUnowned(make_unique<SliderTrackTick>()))
{
	mDirectionSpecifiedSource.AddValueChangedHandler(bind(&SliderBase::UpdateEffectiveDirection, this));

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

DirectionSpec SliderBase::GetSpecifiedDirection() const
{
	return mDirectionSpecifiedSource.GetValue();
}

void SliderBase::SetSpecifiedDirection(DirectionSpec direction)
{
	mDirectionSpecifiedSource.SetValue(direction);
}

Direction SliderBase::GetEffectiveDirection() const
{
	return GetSpecifiedDirection().Compute(GetEffectiveFlow());
}

/* TODO:
shared_ptr<Source<Layout::Direction>> SliderBase::GetSpecifiedDirectionSource() const
{
	return mDirectionSpecifiedSource.GetInnerSource();
}

void SliderBase::SetSpecifiedDirectionSource(const shared_ptr<Source<Layout::Direction>> &directionSource)
{
	mDirectionSpecifiedSource.SetInnerSource(directionSource);
}
*/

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

	handle->SetAxis(GetEffectiveDirection().Axis);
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

	handle->SetAxis(GetEffectiveDirection().Axis);
	handle->AddPoseChangedHandler(bind(&SliderBase::HandleMidHandleMoved, this, handle, _1, _2));
	handle->mWrapperSource.AddValueChangedHandler(bind(&SliderBase::HandleMidHandleValueChanged, this, handle, _1, _2));
	handle->mGrabDetached.connect(bind(&SliderBase::HandleMidHandleReleased, this, handle));

	return handle;
}

Length SliderBase::MapValueToPa(double value) const
{
	const auto alongAxis = GetEffectiveDirection().Axis;
	
	const double min = GetMinimumNocrash();
	const double max = GetMaximumNocrash();

	double ratio;

	if ((max - min) != 0.0)
		ratio = (value - min)/(max - min);
	else
		ratio = 0;

	return
		(1.0 - ratio) * alongAxis(mTrackTickStart->GetPosition()) +
		ratio * alongAxis(mTrackTickEnd->GetPosition());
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
	UpdateEffectiveDirection();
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
	
	const auto translucentMaterial = GetTheme()->GetMaterial(Xr::detail::Material::Translucent);
	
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
	const auto alongAxis = GetEffectiveDirection().Axis;
	
	if (handle->GetIsGrabbed() && (oldPose != newPose))
	{
		auto minPa = alongAxis(mTrackTickStart->GetPosition());
		auto rangePa = alongAxis(mTrackTickEnd->GetPosition()) - minPa;
		double ratio = (alongAxis(handle->GetPosition()) - minPa)/rangePa;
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
	const auto alongAxis = GetEffectiveDirection().Axis;
	
	if (handle->GetIsGrabbed() && (oldPose != newPose))
	{
		auto minPa = alongAxis(mTrackTickStart->GetPosition());
		auto rangePa = alongAxis(mTrackTickEnd->GetPosition()) - minPa;
		const double minVal = GetMinimum();
		const double maxVal = GetMaximum();

		const double lowerRatio = (alongAxis(handle->GetPosition() - handle->GetSize()/2) - minPa)/rangePa;
		const double upperRatio = (alongAxis(handle->GetPosition() + handle->GetSize()/2) - minPa)/rangePa;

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
	const auto &flow = GetEffectiveFlow();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();
	const auto alongAxis = GetEffectiveDirection().Axis;

	SizeConstraints sizeConstraints;

	switch (alongAxis)
	{
		case Axis::X:
			sizeConstraints.Minimum = { zeroLength, height, depth };
			sizeConstraints.Maximum = { infLength, height, depth };
			sizeConstraints.Preferred = { 4 * height, height, depth };
			break;
		case Axis::Y:
			sizeConstraints.Minimum = { height, zeroLength, depth };
			sizeConstraints.Maximum = { height, infLength, depth };
			sizeConstraints.Preferred = { height, 4 * height, depth };
			break;
		case Axis::Z:
			switch (flow.Orientation)
			{
				case Orientation::Horizontal:
					sizeConstraints.Minimum = { depth, height, zeroLength };
					sizeConstraints.Maximum = { depth, height, infLength };
					sizeConstraints.Preferred = { depth, height, 4 * height };
					break;
				case Orientation::Vertical:
					sizeConstraints.Minimum = { height, depth, zeroLength };
					sizeConstraints.Maximum = { height, depth, infLength };
					sizeConstraints.Preferred = { height, depth, 4 * height };
					break;
			}
			break;
	}

	SetSizeConstraints(sizeConstraints);
}

void SliderBase::UpdateTrack()
{
	const auto alongAxis = GetEffectiveDirection().Axis;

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
		auto segment = AddChildUnowned(make_unique<SliderTrackSegment>(alongAxis));

		// TODO: segment->mPokeStarted.connect(bind(&SliderBase::HandleSegmentPoked, this, segment.get(), _1));

		mTrackSegments.push_back(move(segment));
	}

	UpdateEffectiveDirection();
}

void SliderBase::UpdateEffectiveDirection()
{
	const auto alongAxis = GetEffectiveDirection().Axis;

	for (const auto &handle : mEndHandles)
		handle->SetAxis(alongAxis);

	for (const auto &handle : mMidHandles)
		handle->SetAxis(alongAxis);

	for (const auto &segment : mTrackSegments)
		segment->SetAxis(alongAxis);

	mTrackTickStart->SetAxis(alongAxis);

	for (const auto &tick : mTrackTicksExtra)
		tick.second->SetAxis(alongAxis);

	mTrackTickEnd->SetAxis(alongAxis);

	UpdateSizeConstraints();
	UpdateThicknesses();
	UpdateTrackArrangement();
}

void SliderBase::UpdateThicknesses()
{
	auto &&theme = GetTheme();
	auto thickness = theme->GetSliderTrackThickness();

	mTrackStart->SetSize({thickness, thickness});
	mTrackEnd->SetSize({thickness, thickness});

	// TODO: This should be based on Layout::Direction, not Layout::Axis?

	const auto &flow = GetEffectiveFlow();
	const auto alongAxis = GetEffectiveDirection().Axis;
	const double tauDiv4 = acos(0.0);

	switch (alongAxis)
	{
		case Axis::X:
			mTrackStart->SetOrientation(roty_quat(tauDiv4));
			mTrackEnd->SetOrientation(roty_quat(-tauDiv4));
			break;
		case Axis::Y:
			mTrackStart->SetOrientation(rotx_quat(tauDiv4));
			mTrackEnd->SetOrientation(rotx_quat(-tauDiv4));
			break;
		case Axis::Z:
			mTrackStart->SetOrientation(identity_quat<double>());

			switch(flow.Orientation)
			{
				case Orientation::Horizontal:
					mTrackEnd->SetOrientation(roty_quat(2*tauDiv4));
					break;
				case Orientation::Vertical:
					mTrackEnd->SetOrientation(rotx_quat(2*tauDiv4));
					break;
			}
			break;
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

	const auto &theme = GetTheme();

	const auto handleLogicalSize =
		vec<Length, 3>
		{
			theme->GetSliderHandleThickness(),
			theme->GetSliderHandleHeight(),
			theme->GetSliderHandleDepth()
		};

	// TODO: This is probably wrong and should be based on Direction, not Flow.
	const auto handlePhysicalSize = GetEffectiveFlow().FromLogicalToPhysicalSizeVec(handleLogicalSize);

	double minVal = GetMinimumNocrash();
	double maxVal = GetMaximumNocrash();

	const auto alongDir = GetEffectiveDirection();
	const auto alongVec = alongDir.GetUnitVec();
	const auto alongAxis = alongDir.Axis;
	
	const auto spanHalf = (GetSize() - handlePhysicalSize)/2;
	const auto tickWidth = GetTheme()->GetSliderTrackTickThickness();

	mTrackStart->SetPosition(cwise_product(-alongVec, spanHalf));
	mTrackEnd->SetPosition(cwise_product(alongVec, spanHalf));

	size_t segIndex = 0;

	mTrackTickStart->SetWidth(tickWidth);
	mTrackTickStart->SetPosition(mTrackStart->GetPosition() + cwise_product(alongVec, mTrackTickStart->GetSize()/2));
	mTrackTickEnd->SetWidth(tickWidth);
	mTrackTickEnd->SetPosition(mTrackEnd->GetPosition() - cwise_product(alongVec, mTrackTickEnd->GetSize()/2));

	for (const auto &handle : mEndHandles)
	{
		handle->SetMinPa(min(alongAxis(mTrackTickStart->GetPosition()), alongAxis(mTrackTickEnd->GetPosition())));
		handle->SetMaxPa(max(alongAxis(mTrackTickStart->GetPosition()), alongAxis(mTrackTickEnd->GetPosition())));
	}

	auto segStart = mTrackTickStart->GetPosition() + cwise_product(alongVec, mTrackTickStart->GetSize()/2);

	for (auto &&extraTickPair : mTrackTicksExtra)
	{
		auto &&extraTick = extraTickPair.second;

		double ratio = (extraTickPair.first - minVal)/(maxVal - minVal);
		extraTick->SetWidth(tickWidth);
		extraTick->SetPosition((1.0 - ratio) * mTrackTickStart->GetPosition() + ratio * mTrackTickEnd->GetPosition());

		auto length = abs(cwise_product_sum(alongVec, extraTick->GetPosition() - segStart)) - cwise_product_sum(alongVec, extraTick->GetSize())/2;
		mTrackSegments[segIndex]->SetLength(length);
		mTrackSegments[segIndex]->SetPosition(segStart + length/2 * alongVec);

		++segIndex;
		segStart = extraTickPair.second->GetPosition() + cwise_product(alongVec, extraTickPair.second->GetSize()/2);
	}

	auto length = abs(cwise_product_sum(alongVec, mTrackTickEnd->GetPosition() - segStart)) - cwise_product_sum(alongVec, mTrackTickEnd->GetSize())/2;
	mTrackSegments[segIndex]->SetLength(length);
	mTrackSegments[segIndex]->SetPosition(segStart + length/2 * alongVec);

	for (const auto &handle : mEndHandles)
		UpdateHandleArrangement(handle.get());

	for (const auto &handle : mMidHandles)
		UpdateHandleArrangement(handle.get());
}

void SliderBase::UpdateHandleArrangement(SliderEndHandle *handle)
{
	if (!handle->GetIsGrabbed())
		handle->SetPosition(MapValueToPa(handle->GetValueNocrash()) * GetAlongAxisVec());

	handle->SetMinPa(MapValueToPa(handle->GetMinimumNocrash()));
	handle->SetMaxPa(MapValueToPa(handle->GetMaximumNocrash()));
}

void SliderBase::UpdateHandleArrangement(SliderMidHandle *handle)
{
	const auto alongAxis = GetEffectiveDirection().Axis;
	
	const auto handleSizeHalf = handle->GetSize()/2;

	if (!handle->GetIsGrabbed())
	{
		const auto value = handle->GetValueNocrash();

		const auto lowerPa = MapValueToPa(value.first);
		const auto upperPa = MapValueToPa(value.second);

		const auto midPa = (lowerPa + upperPa)/2;

		handle->SetPosition(midPa * GetAlongAxisVec());
		handle->SetLength(abs(upperPa - lowerPa));
	}

	const auto minValPa = MapValueToPa(handle->GetMinimumNocrash());
	const auto maxValPa = MapValueToPa(handle->GetMaximumNocrash());

	handle->SetMinPa(min(minValPa, maxValPa) + alongAxis(handleSizeHalf));
	handle->SetMaxPa(max(minValPa, maxValPa) - alongAxis(handleSizeHalf));
}

vec<double, 3> SliderBase::GetAlongAxisVec() const
{
	return GetEffectiveDirection().Axis.GetPositiveUnitVec();
}
