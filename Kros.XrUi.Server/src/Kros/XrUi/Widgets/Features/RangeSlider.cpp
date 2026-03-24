/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define BOOST_BIND_NO_PLACEHOLDERS

#include "RangeSlider.hpp"

#include <limits>

#include "../SliderHandle.hpp"
#include "../SliderFilling.hpp"
#include "../detail/SliderTrackSegment.hpp"
#include "../detail/SliderTrackTick.hpp"

#include "Kros/XrUi/Sources/TieSource.hpp"
#include "Kros/XrUi/Sources/UntieSource.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail;
using namespace Kros::XrUi::Widgets::Features;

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
	RangeSlider(name, source, DirectionSpec::Next)
{
}

RangeSlider::RangeSlider
(
	const utf8 &name,
	const shared_ptr<Source<std::pair<double, double>>> &source,
	DirectionSpec direction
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
	DirectionSpec direction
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
	DirectionSpec direction
) :
	WrapperFeature(name, source, minimumSource, maximumSource, direction),
	mHandleLower
	(
		mInnerWidget->CreateHandle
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
		mInnerWidget->CreateHandle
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
		mInnerWidget->CreateFilling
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

DirectionSpec RangeSlider::GetSpecifiedDirection() const
{
	return mInnerWidget->GetSpecifiedDirection();
}

void RangeSlider::SetSpecifiedDirection(DirectionSpec direction)
{
	mInnerWidget->SetSpecifiedDirection(direction);
}

Direction RangeSlider::GetEffectiveDirection() const
{
	return mInnerWidget->GetEffectiveDirection();
}

/* TODO: 
shared_ptr<Source<Layout::Direction>> RangeSlider::GetDirectionSource() const
{
	return mInnerWidget->GetDirectionSource();
}

void RangeSlider::SetDirectionSource(const shared_ptr<Source<Layout::Direction>> &directionSource)
{
	mInnerWidget->SetDirectionSource(directionSource);
}
*/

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
	return GetEffectiveDirection().Axis(vec);
}

template <typename V, typename E>
E &RangeSlider::Pa(V &vec) const
{
	return GetEffectiveDirection().Axis(vec);
}
