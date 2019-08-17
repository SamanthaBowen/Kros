#define BOOST_BIND_NO_PLACEHOLDERS

#include "RangeSlider.hpp"

#include <limits>

#include "../detail/SliderEndHandle.hpp"
#include "../detail/SliderMidHandle.hpp"
#include "../detail/SliderTrackSegment.hpp"
#include "../detail/SliderTrackTick.hpp"

#include "Unicorn/Xr/Sources/TieSource.hpp"
#include "Unicorn/Xr/Sources/UntieSource.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets::detail;
using namespace Unicorn::Xr::Widgets::Features;

// TODO: Disable Handle when Source is read-only.
// TODO: Remove handle when Source is unreadable.
// TODO: Overhaul Passing Grabs from one Widget to another.

RangeSlider::RangeSlider() :
	RangeSlider("Unnamed Range Slider")
{
}

RangeSlider::RangeSlider(const utf8 &name) :
	RangeSlider(name, make_shared<StorageSource<pair<double, double>>>(pair<double, double>{0.0, 1.0}))
{
}

RangeSlider::RangeSlider(const shared_ptr<Source<pair<double, double>>> &source) :
	RangeSlider("Unnamed Range Slider", source)
{
}

RangeSlider::RangeSlider(const utf8 &name, const shared_ptr<Source<pair<double, double>>> &source) :
	RangeSlider(name, source, Layout::Direction::Next)
{
}

RangeSlider::RangeSlider
(
	const utf8 &name,
	const shared_ptr<Source<std::pair<double, double>>> &source,
	Layout::Direction direction
) :
	RangeSlider
	(
		name, source,
		make_shared<StorageSource<double>>(0.0),
		make_shared<StorageSource<double>>(1.0),
		direction
	)
{
}

RangeSlider::RangeSlider
(
	const shared_ptr<Source<pair<double, double>>> &source,
	const shared_ptr<Source<double>> &minimumSource,
	const shared_ptr<Source<double>> &maximumSource,
	Layout::Direction direction
) :
	RangeSlider("Unnamed Range Slider", source, minimumSource, maximumSource, direction)
{
}

namespace
{
	void NoopDelete(void *ptr)
	{
	}
}

RangeSlider::RangeSlider
(
	const utf8 &name,
	const shared_ptr<Source<pair<double, double>>> &source,
	const shared_ptr<Source<double>> &minimumSource,
	const shared_ptr<Source<double>> &maximumSource,
	Layout::Direction direction
) :
	WrapperFeature(name, source, minimumSource, maximumSource, direction),
	mHandleLower
	(
		mInnerWidget->CreateEndHandle
		(
			make_shared<UntieSource<pair<double, double>, 0>>
			(
				shared_ptr<Source<pair<double, double>>>
				(
					GetWrapperSource(),
					NoopDelete
				)
			),
			make_shared<TieSource<pair<double, double>>>
			(
				shared_ptr<Source<double>>
				(
					mInnerWidget->GetMinimumWrapperSource(),
					NoopDelete
				),
				make_shared<UntieSource<pair<double, double>, 1>>
				(
					shared_ptr<Source<pair<double, double>>>
					(
						GetWrapperSource(),
						NoopDelete
					)
				)
			)
		)
	),
	mHandleUpper
	(
		mInnerWidget->CreateEndHandle
		(
			make_shared<UntieSource<pair<double, double>, 1>>
			(
				shared_ptr<Source<pair<double, double>>>
				(
					GetWrapperSource(),
					NoopDelete
				)
			),
			make_shared<TieSource<pair<double, double>>>
			(
				make_shared<UntieSource<pair<double, double>, 0>>
				(
					shared_ptr<Source<pair<double, double>>>
					(
						GetWrapperSource(),
						NoopDelete
					)
				),
				shared_ptr<Source<double>>
				(
					mInnerWidget->GetMaximumWrapperSource(),
					NoopDelete
				)
			)
		)
	),
	mFilling
	(
		mInnerWidget->CreateMidHandle
		(
			shared_ptr<Source<pair<double, double>>>
			(
				GetWrapperSource(),
				NoopDelete
			),
			make_shared<TieSource<pair<double, double>>>
			(
				shared_ptr<Source<double>>
				(
					mInnerWidget->GetMinimumWrapperSource(),
					NoopDelete
				),
				shared_ptr<Source<double>>
				(
					mInnerWidget->GetMaximumWrapperSource(),
					NoopDelete
				)
			)
		)
	)
{
	/* TODO:
	mInnerTickPokedConnection = mInnerWidget->AddTickPokedHandler(bind(&RangeSlider::HandleTickPoked, this, _1, _2));
	mInnerSegmentPokedConnection = mInnerWidget->AddSegmentPokedHandler(bind(&RangeSlider::HandleSegmentPoked, this, _1, _2));
	*/
}

Layout::Direction RangeSlider::GetDirection() const
{
	return mInnerWidget->GetDirection();
}

void RangeSlider::SetDirection(const Layout::Direction &direction)
{
	mInnerWidget->SetDirection(direction);
}

shared_ptr<Source<Layout::Direction>> RangeSlider::GetDirectionSource() const
{
	return mInnerWidget->GetDirectionSource();
}

void RangeSlider::SetDirectionSource(const shared_ptr<Source<Layout::Direction>> &directionSource)
{
	mInnerWidget->SetDirectionSource(directionSource);
}

double RangeSlider::GetMinimum() const
{
	return mInnerWidget->GetMinimum();
}

void RangeSlider::SetMinimum(double minimum)
{
	mInnerWidget->SetMinimum(minimum);
}

shared_ptr<Source<double>> RangeSlider::GetMinimumSource() const
{
	return mInnerWidget->GetMinimumSource();
}

void RangeSlider::SetMinimumSource(const std::shared_ptr<Source<double>> &minimumSource)
{
	mInnerWidget->SetMinimumSource(minimumSource);
}

double RangeSlider::GetMaximum() const
{
	return mInnerWidget->GetMaximum();
}

void RangeSlider::SetMaximum(double maximum)
{
	mInnerWidget->SetMaximum(maximum);
}

shared_ptr<Source<double>> RangeSlider::GetMaximumSource() const
{
	return mInnerWidget->GetMaximumSource();
}

void RangeSlider::SetMaximumSource(const std::shared_ptr<Source<double>> &maximumSource)
{
	mInnerWidget->SetMaximumSource(maximumSource);
}

bool RangeSlider::GetSnapsToTicks() const
{
	return mInnerWidget->GetSnapsToTicks();
}

void RangeSlider::SetSnapsToTicks(bool snapsToTicks)
{
	mInnerWidget->SetSnapsToTicks(snapsToTicks);
}

shared_ptr<Source<bool>> RangeSlider::GetSnapsToTicksSource() const
{
	return mInnerWidget->GetSnapsToTicksSource();
}

void RangeSlider::SetSnapsToTicksSource(const std::shared_ptr<Source<bool>> &snapsToTicksSource)
{
	mInnerWidget->SetSnapsToTicksSource(snapsToTicksSource);
}

/* TODO:
void RangeSlider::HandleTickPoked(const shared_ptr<SliderTrackTick> &tick, const shared_ptr<Poke> &poke)
{
	// TODO: Use nearest handle.
	//mHandle->SetPosition(tick->GetPosition());
}

void RangeSlider::HandleSegmentPoked(const shared_ptr<SliderTrackSegment> &segment, const shared_ptr<Poke> &poke)
{
	// TODO: Use nearest handle.
	/-*
	auto position = boost::qvm::vec<double, 3>{0.0, 0.0, 0.0};

	Pa(position) = Pa(grab->GetPose().RelativeTo(GetAbsolutePose()).Position);
	mHandle->SetPosition(position);
	*-/
}
*/

template <typename V, typename E>
E RangeSlider::Pa(const V &vec) const
{
	switch (GetDirection().GetOrientation(GetLayoutFlow()))
	{
		case Layout::Orientation::Horizontal:
		case Layout::Orientation::Auto:
			return boost::qvm::X(vec);
		case Layout::Orientation::Vertical:
			return boost::qvm::Y(vec);
	}
}

template <typename V, typename E>
E &RangeSlider::Pa(V &vec) const
{
	switch (GetDirection().GetOrientation(GetLayoutFlow()))
	{
		case Layout::Orientation::Horizontal:
		case Layout::Orientation::Auto:
			return boost::qvm::X(vec);
		case Layout::Orientation::Vertical:
			return boost::qvm::Y(vec);
	}
}
