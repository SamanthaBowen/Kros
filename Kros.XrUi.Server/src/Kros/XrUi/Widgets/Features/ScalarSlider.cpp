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

#include "ScalarSlider.hpp"

#include <limits>

#include "../SliderHandle.hpp"
#include "../SliderFilling.hpp"
#include "../detail/SliderTrackSegment.hpp"
#include "../detail/SliderTrackTick.hpp"

#include "Kros/XrUi/Sources/TieSource.hpp"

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

ScalarSlider::ScalarSlider() :
	ScalarSlider("Unnamed Scalar Slider")
{
}

ScalarSlider::ScalarSlider(const utf8 &name) :
	ScalarSlider(name, make_shared<StorageSource<double>>(0.0))
{
}

ScalarSlider::ScalarSlider(const utf8 &name, const shared_ptr<Source<double>> &source) :
	ScalarSlider(name, source, DirectionSpec::Next)
{
}

namespace
{
	void NoopDelete(void *ptr)
	{
	}
}

ScalarSlider::ScalarSlider
(
	const utf8 &name,
	const shared_ptr<Source<double>> &source,
	DirectionSpec direction
) :
	WrapperFeature(name, source, direction),
	mHandle
	(
		mInnerWidget->CreateHandle
		(
			shared_ptr<Source<double>>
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
	),
	mFilling
	(
		mInnerWidget->CreateFilling
		(
			make_shared<TieSource<pair<double, double>>>
			(
				make_shared<StorageSource<const double>>(0),
				shared_ptr<Source<double>>
				(
					GetWrapperSource(),
					[](auto &&ptr) {}
				)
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
	mFilling->SetIsEnabled(false);

	/* TODO:
	mInnerTickPokedConnection = mInnerWidget->AddTickPokedHandler(bind(&ScalarSlider::HandleTickPoked, this, _1, _2));
	mInnerSegmentPokedConnection = mInnerWidget->AddSegmentPokedHandler(bind(&ScalarSlider::HandleSegmentPoked, this, _1, _2));
	*/
}

DirectionSpec ScalarSlider::GetSpecifiedDirection() const
{
	return mInnerWidget->GetSpecifiedDirection();
}

void ScalarSlider::SetSpecifiedDirection(DirectionSpec direction)
{
	mInnerWidget->SetSpecifiedDirection(direction);
}

Direction ScalarSlider::GetEffectiveDirection() const
{
	return mInnerWidget->GetEffectiveDirection();
}

/* TODO: 
shared_ptr<Source<Layout::Direction>> ScalarSlider::GetDirectionSource() const
{
	return mInnerWidget->GetDirectionSource();
}

void ScalarSlider::SetDirectionSource(const shared_ptr<Source<Layout::Direction>> &directionSource)
{
	mInnerWidget->SetDirectionSource(directionSource);
}
*/

double ScalarSlider::GetMinimum() const
{
	return mInnerWidget->GetMinimum();
}

void ScalarSlider::SetMinimum(double minimum)
{
	mInnerWidget->SetMinimum(minimum);
}

shared_ptr<Source<double>> ScalarSlider::GetMinimumSource() const
{
	return mInnerWidget->GetMinimumSource();
}

void ScalarSlider::SetMinimumSource(std::shared_ptr<Source<double>> minimumSource)
{
	mInnerWidget->SetMinimumSource(move(minimumSource));
}

double ScalarSlider::GetMaximum() const
{
	return mInnerWidget->GetMaximum();
}

void ScalarSlider::SetMaximum(double maximum)
{
	mInnerWidget->SetMaximum(maximum);
}

shared_ptr<Source<double>> ScalarSlider::GetMaximumSource() const
{
	return mInnerWidget->GetMaximumSource();
}

void ScalarSlider::SetMaximumSource(std::shared_ptr<Source<double>> maximumSource)
{
	mInnerWidget->SetMaximumSource(move(maximumSource));
}

bool ScalarSlider::GetSnapsToTicks() const
{
	return mInnerWidget->GetSnapsToTicks();
}

void ScalarSlider::SetSnapsToTicks(bool snapsToTicks)
{
	mInnerWidget->SetSnapsToTicks(snapsToTicks);
}

shared_ptr<Source<bool>> ScalarSlider::GetSnapsToTicksSource() const
{
	return mInnerWidget->GetSnapsToTicksSource();
}

void ScalarSlider::SetSnapsToTicksSource(const std::shared_ptr<Source<bool>> &snapsToTicksSource)
{
	mInnerWidget->SetSnapsToTicksSource(snapsToTicksSource);
}

/* TODO:
void ScalarSlider::HandleTickPoked(const shared_ptr<SliderTrackTick> &tick, const shared_ptr<Poke> &poke)
{
	mHandle->SetPosition(tick->GetPosition());
}

void ScalarSlider::HandleSegmentPoked(const shared_ptr<SliderTrackSegment> &segment, const shared_ptr<Poke> &poke)
{
	auto position = boost::qvm::vec<double, 3>{0.0, 0.0, 0.0};

	Pa(position) = Pa(grab->GetPose().RelativeTo(GetAbsolutePose()).Position);
	mHandle->SetPosition(position);
}
*/

template <typename V, typename E>
E ScalarSlider::Pa(const V &vec) const
{
	return GetEffectiveDirection().Axis(vec);
}

template <typename V, typename E>
E &ScalarSlider::Pa(V &vec) const
{
	return GetEffectiveDirection().Axis(vec);
}
