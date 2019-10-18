#include "SliderTrackSegment.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail;

SliderTrackSegment::SliderTrackSegment(Layout::Axis axis) :
	Widget("Slider Track Segment"),
	mAxis(axis),
	mLength(0),
	mBack(AddChildUnowned(make_unique<Plane>(true))),
	mEdge0(AddChildUnowned(make_unique<Plane>(true))),
	mEdge1(AddChildUnowned(make_unique<Plane>(true)))
{
}

/* TODO:
bool SliderTrackSegment::GetPokeTargetable() const
{
	return true;
}
*/

Layout::Axis SliderTrackSegment::GetAxis() const
{
	return mAxis;
}

void SliderTrackSegment::SetAxis(Layout::Axis axis)
{
	mAxis = axis;
	UpdateParts();
}

Geometry::Length SliderTrackSegment::GetLength() const
{
	return mLength;
}

void SliderTrackSegment::SetLength(Geometry::Length length)
{
	mLength = length;
	UpdateParts();
}

void SliderTrackSegment::HandleThemeChanged()
{
	const auto translucentMaterial = GetTheme()->GetMaterial(Material::Translucent);
	
	mBack->SetMaterial(translucentMaterial);
	mEdge0->SetMaterial(translucentMaterial);
	mEdge1->SetMaterial(translucentMaterial);
}

void SliderTrackSegment::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// Z-Axis Segments Depend on Flow
	UpdateParts();
}

/* TODO:
void SliderTrackSegment::HandlePokeStarted(const shared_ptr<Poke> &poke)
{
	mPokeStarted(poke);
}
*/

namespace
{
	template <typename Lhs, typename Rhs>
	auto BoostQvmMul(Lhs &&lhs, Rhs &&rhs)
	{
		return boost::qvm::operator *(forward<Lhs>(lhs), forward<Rhs>(rhs));
	}
}

void SliderTrackSegment::UpdateParts()
{
	constexpr auto zeroLength = Length::from_value(0);

	// TODO: Refactor

	const double tauDiv4 = acos(0.0);
	const auto thickness = GetTheme()->GetSliderTrackThickness();

	switch (mAxis)
	{
		case Layout::Axis::X:
			mBack->SetSize(mLength, thickness);
			mBack->SetPose({ zeroLength, zeroLength, -thickness/2 }, identity_quat<double>());
			mEdge0->SetSize(mLength, thickness);
			mEdge0->SetPose({ zeroLength, thickness/2, zeroLength }, rotx_quat(tauDiv4));
			mEdge1->SetSize(mLength, thickness);
			mEdge1->SetPose({ zeroLength, -thickness/2, zeroLength }, rotx_quat(-tauDiv4));

			SetSize(mLength, thickness, thickness);
			break;
		case Layout::Axis::Y:
			mBack->SetSize(thickness, mLength);
			mBack->SetPose({ zeroLength, zeroLength, -thickness/2 }, identity_quat<double>());
			mEdge0->SetSize(thickness, mLength);
			mEdge0->SetPose({ -thickness/2, zeroLength, zeroLength }, roty_quat(tauDiv4));
			mEdge1->SetSize(thickness, mLength);
			mEdge1->SetPose({ thickness/2, zeroLength, zeroLength }, roty_quat(-tauDiv4));

			SetSize(thickness, mLength, thickness);
			break;
		case Layout::Axis::Z:
		{
			const auto &flow = GetLayoutFlow();
			const int8_t pld = int8_t(flow.PrimaryLinearDirection);

			switch (flow.Orientation)
			{
				case Layout::Orientation::Horizontal:
					mBack->SetSize(mLength, thickness);
					mBack->SetPose({ -pld*thickness/2, zeroLength, zeroLength }, roty_quat(pld*tauDiv4));
					mEdge0->SetSize(mLength, thickness);
					mEdge0->SetPose({ zeroLength, thickness/2, zeroLength }, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(tauDiv4)));
					mEdge1->SetSize(mLength, thickness);
					mEdge1->SetPose({ zeroLength, -thickness/2, zeroLength }, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					break;
				case Layout::Orientation::Vertical:
					mBack->SetSize({thickness, mLength});
					mBack->SetPose({ zeroLength, -pld*thickness/2, zeroLength }, rotx_quat(pld*tauDiv4));
					mEdge0->SetSize({thickness, mLength});
					mEdge0->SetPose({ -thickness/2, zeroLength, zeroLength }, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mEdge1->SetSize({thickness, mLength});
					mEdge1->SetPose({ thickness/2, zeroLength, zeroLength }, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(-tauDiv4)));
					break;
				case Layout::Orientation::Auto:
					throw logic_error("Internal Unicorn Error: Calculated flow should not have auto orientation.");
			}

			SetSize(thickness, thickness, mLength);
		}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}
