#include "SliderTrackSegment.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets::detail;

SliderTrackSegment::SliderTrackSegment(Flow::ContentAxis axis) :
	Widget("Slider Track Segment"),
	mAxis(axis),
	mLength(0),
	mBack(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mEdge0(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mEdge1(AddChild(yield_shared(new Plane(Material::Inert, true))))
{
}

/* TODO:
bool SliderTrackSegment::GetPokeTargetable() const
{
	return true;
}
*/

ContentAxis SliderTrackSegment::GetFlowAxis() const
{
	return mAxis;
}

void SliderTrackSegment::SetFlowAxis(ContentAxis axis)
{
	mAxis = axis;
	UpdateParts();
}

double SliderTrackSegment::GetLength() const
{
	return mLength;
}

void SliderTrackSegment::SetLength(double length)
{
	mLength = length;
	UpdateParts();
}

void SliderTrackSegment::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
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
	// TODO: Refactor

	const double tauDiv4 = acos(0.0);
	double thickness = GetTheme()->GetSliderTrackThickness();

	switch (mAxis)
	{
		case ContentAxis::X:
			mBack->SetSize({mLength, thickness});
			mBack->SetPose({0, 0, -thickness/2});
			mEdge0->SetSize({mLength, thickness});
			mEdge0->SetPose({0, thickness/2, 0}, rotx_quat(tauDiv4));
			mEdge1->SetSize({mLength, thickness});
			mEdge1->SetPose({0, -thickness/2, 0}, rotx_quat(-tauDiv4));

			SetSize(mLength, thickness, thickness);
			break;
		case ContentAxis::Y:
			mBack->SetSize({thickness, mLength});
			mBack->SetPose({0, 0, -thickness/2});
			mEdge0->SetSize({thickness, mLength});
			mEdge0->SetPose({-thickness/2, 0, 0}, roty_quat(tauDiv4));
			mEdge1->SetSize({thickness, mLength});
			mEdge1->SetPose({thickness/2, 0, 0}, roty_quat(-tauDiv4));

			SetSize(thickness, mLength, thickness);
			break;
		case ContentAxis::Z:
		{
			const auto &flow = GetFlow();
			const int8_t pld = int8_t(flow.PrimaryLinearDirection);

			switch (flow.Orientation)
			{
				case ContentOrientation::Horizontal:
					mBack->SetSize({mLength, thickness});
					mBack->SetPose({-pld*thickness/2, 0, 0}, roty_quat(pld*tauDiv4));
					mEdge0->SetSize({mLength, thickness});
					mEdge0->SetPose({0, thickness/2, 0}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(tauDiv4)));
					mEdge1->SetSize({mLength, thickness});
					mEdge1->SetPose({0, -thickness/2, 0}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					break;
				case ContentOrientation::Vertical:
					mBack->SetSize({thickness, mLength});
					mBack->SetPose({0, -pld*thickness/2, 0}, rotx_quat(pld*tauDiv4));
					mEdge0->SetSize({thickness, mLength});
					mEdge0->SetPose({-thickness/2, 0, 0}, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mEdge1->SetSize({thickness, mLength});
					mEdge1->SetPose({thickness/2, 0, 0}, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(-tauDiv4)));
					break;
				case ContentOrientation::Auto:
					throw logic_error("Internal Unicorn Error: Calculated flow should not have auto orientation.");
			}

			SetSize(thickness, thickness, mLength);
		}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}
