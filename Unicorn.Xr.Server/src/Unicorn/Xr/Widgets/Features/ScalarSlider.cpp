#define BOOST_BIND_NO_PLACEHOLDERS

#include "ScalarSlider.hpp"

#include <limits>

#include "../detail/SliderEndHandle.hpp"
#include "../detail/SliderMidHandle.hpp"
#include "../detail/SliderTrackSegment.hpp"
#include "../detail/SliderTrackTick.hpp"

#include "Unicorn/Xr/Sources/TieSource.hpp"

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

ScalarSlider::ScalarSlider() :
	ScalarSlider("Unnamed Scalar Slider")
{
}

ScalarSlider::ScalarSlider(const utf8 &name) :
	ScalarSlider(name, make_shared<StorageSource<double>>(0.0))
{
}

ScalarSlider::ScalarSlider(const utf8 &name, const shared_ptr<Source<double>> &source) :
	ScalarSlider(name, source, Layout::Direction::Next)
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
	Layout::Direction direction
) :
	WrapperFeature(name, source, direction),
	mHandle
	(
		mInnerWidget->CreateEndHandle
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
		mInnerWidget->CreateMidHandle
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

Layout::Direction ScalarSlider::GetDirection() const
{
	return mInnerWidget->GetDirection();
}

void ScalarSlider::SetDirection(const Layout::Direction &direction)
{
	mInnerWidget->SetDirection(direction);
}

shared_ptr<Source<Layout::Direction>> ScalarSlider::GetDirectionSource() const
{
	return mInnerWidget->GetDirectionSource();
}

void ScalarSlider::SetDirectionSource(const shared_ptr<Source<Layout::Direction>> &directionSource)
{
	mInnerWidget->SetDirectionSource(directionSource);
}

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

void ScalarSlider::SetMinimumSource(const std::shared_ptr<Source<double>> &minimumSource)
{
	mInnerWidget->SetMinimumSource(minimumSource);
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

void ScalarSlider::SetMaximumSource(const std::shared_ptr<Source<double>> &maximumSource)
{
	mInnerWidget->SetMaximumSource(maximumSource);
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
E &ScalarSlider::Pa(V &vec) const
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
