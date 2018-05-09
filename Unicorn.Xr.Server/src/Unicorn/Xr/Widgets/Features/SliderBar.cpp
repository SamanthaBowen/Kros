#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderBar.hpp"

#include <limits>
#include "../detail/SliderHandle.hpp"
#include "../detail/SliderTrackSegment.hpp"
#include "../detail/SliderTrackTick.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets::detail;
using namespace Unicorn::Xr::Widgets::Features;

// TODO: Disable Handle when Source is read-only.
// TODO: Remove handle when Source is unreadable.
// TODO: Overhaul Passing Grabs from one Widget to another.

SliderBar::SliderBar() :
	SliderBar("Unnamed Value Slider")
{
}

SliderBar::SliderBar(const utf8 &name) :
	SliderBar(name, make_shared<StorageSource<double>>(0.0))
{
}

SliderBar::SliderBar(const utf8 &name, const shared_ptr<Source<double>> &source) :
	WrapperFeature(name, source),
	mHandle(mInnerWidget->CreateHandle())
{
	mInnerTickGrabbedConnection = mInnerWidget->AddTickGrabbedHandler(bind(&SliderBar::HandleTickGrabbed, this, _1, _2));
	mInnerSegmentGrabbedConnection = mInnerWidget->AddSegmentGrabbedHandler(bind(&SliderBar::HandleSegmentGrabbed, this, _1, _2));

	mHandle->mWrapperSource.SetInnerSource
	(
		shared_ptr<Source<double>>
		(
			GetWrapperSource(),
			[](auto &&ptr) {}
		)
	);
}

ContentDirection SliderBar::GetDirection() const
{
	return mInnerWidget->GetDirection();
}

void SliderBar::SetDirection(const ContentDirection &direction)
{
	mInnerWidget->SetDirection(direction);
}

shared_ptr<Source<ContentDirection>> SliderBar::GetDirectionSource() const
{
	return mInnerWidget->GetDirectionSource();
}

void SliderBar::SetDirectionSource(const shared_ptr<Source<ContentDirection>> &directionSource)
{
	mInnerWidget->SetDirectionSource(directionSource);
}

double SliderBar::GetMinimum() const
{
	return mInnerWidget->GetMinimum();
}

void SliderBar::SetMinimum(double minimum)
{
	mInnerWidget->SetMinimum(minimum);
}

shared_ptr<Source<double>> SliderBar::GetMinimumSource() const
{
	return mInnerWidget->GetMinimumSource();
}

void SliderBar::SetMinimumSource(const std::shared_ptr<Source<double>> &minimumSource)
{
	mInnerWidget->SetMinimumSource(minimumSource);
}

double SliderBar::GetMaximum() const
{
	return mInnerWidget->GetMaximum();
}

void SliderBar::SetMaximum(double maximum)
{
	mInnerWidget->SetMaximum(maximum);
}

shared_ptr<Source<double>> SliderBar::GetMaximumSource() const
{
	return mInnerWidget->GetMaximumSource();
}

void SliderBar::SetMaximumSource(const std::shared_ptr<Source<double>> &maximumSource)
{
	mInnerWidget->SetMaximumSource(maximumSource);
}

bool SliderBar::GetSnapsToTicks() const
{
	return mInnerWidget->GetSnapsToTicks();
}

void SliderBar::SetSnapsToTicks(bool snapsToTicks)
{
	mInnerWidget->SetSnapsToTicks(snapsToTicks);
}

shared_ptr<Source<bool>> SliderBar::GetSnapsToTicksSource() const
{
	return mInnerWidget->GetSnapsToTicksSource();
}

void SliderBar::SetSnapsToTicksSource(const std::shared_ptr<Source<bool>> &snapsToTicksSource)
{
	mInnerWidget->SetSnapsToTicksSource(snapsToTicksSource);
}

void SliderBar::HandleTickGrabbed(const shared_ptr<SliderTrackTick> &tick, const shared_ptr<Grab> &grab)
{
	mHandle->SetPosition(tick->GetPosition());
	mHandle->AttachGrab(grab);
}

void SliderBar::HandleSegmentGrabbed(const shared_ptr<SliderTrackSegment> &segment, const shared_ptr<Grab> &grab)
{
	auto position = boost::qvm::vec<double, 3>{0.0, 0.0, 0.0};

	Pa(position) = Pa(grab->GetPose().RelativeTo(GetAbsolutePose()).Position);
	mHandle->SetPosition(position);
	mHandle->AttachGrab(grab);
}
