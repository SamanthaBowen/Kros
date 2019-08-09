#include "KeyFace.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::detail;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

KeyFace::KeyFace() :
	Widget("Key Face")
{
}

void KeyFace::SetLabelValues
(
	optional<utf8> lv0,
	optional<utf8> lv1,
	optional<utf8> lv2,
	optional<utf8> lv3
)
{
	UpdateLabelValue(mLabel0, move(lv0));
	UpdateLabelValue(mLabel1, move(lv1));
	UpdateLabelValue(mLabel2, move(lv2));
	UpdateLabelValue(mLabel3, move(lv3));

	UpdateLabelArrangement();
}

void KeyFace::HandleThemeChanged()
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());
	const auto &theme = GetTheme();

	SizeSpecs sizeSpecs;
	sizeSpecs.Minimum = { 0*m, 0*m, theme->GetCaretDepth() };
	sizeSpecs.Preferred = { 0*m, 0*m, theme->GetCaretDepth() };
	sizeSpecs.Maximum = { infLength, infLength, theme->GetCaretDepth() };

	SetSizeSpecs(sizeSpecs);
}

void KeyFace::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	UpdateLabelArrangement();
}

void KeyFace::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateLabelArrangement();
}

namespace
{
	template <typename T>
	vec<T, 3> cwise_product(const vec<T, 3> &lhs, const vec<T, 3> &rhs)
	{
		return vec<T, 3>{ X(lhs) * X(rhs), Y(lhs) * Y(rhs), Z(lhs) * Z(rhs) };
	}
}

void KeyFace::UpdateLabelValue(unique_ptr<Label> &label, optional<utf8> value)
{
	if (value)
	{
		if (!label)
		{
			label = AddChildUnowned(make_unique<Label>("Label"));
			label->AddSizeChangedHandler([this](auto &&o, auto &&n) { UpdateLabelArrangement(); });
			label->SetCharacterHeightSource(make_shared<StorageSource<Length>>(0.75*cm));
		}
		label->SetValue(*value);
		// TODO: Make this larger than the default 1.5cm.
		label->SetCharacterHeight(1*cm);
	}
	else if (label)
		RemoveChild(exchange(label, nullptr));
}

void KeyFace::UpdateLabelArrangement()
{
	if (mLabel0)
	{
		if (mLabel1)
		{
			const auto sizeHalf = 0.5*GetSize();
			const auto flow = GetFlow();
			const auto secDir = flow.GetSecondaryPhysicalDirection().GetUnitVec();
			const auto priDir = flow.GetPrimaryPhysicalDirection().GetUnitVec();
			const auto off0 = sizeHalf - 0.5*mLabel0->GetSize();
			const auto off1 = sizeHalf - 0.5*mLabel1->GetSize();

			if (mLabel2)
			{
				// |1 3|
				// |   |
				// |0 2|

				const auto off2 = sizeHalf - 0.5*mLabel2->GetSize();

				mLabel0->SetPose(Pose((-flow.Pd(off0) * priDir) + (-flow.Sd(off0) * secDir)));
				mLabel1->SetPose(Pose((-flow.Pd(off1) * priDir) + (flow.Sd(off1) * secDir)));
				mLabel2->SetPose(Pose((flow.Pd(off2) * priDir) + (-flow.Sd(off2) * secDir)));

				if(mLabel3)
				{
					const auto off3 = sizeHalf - 0.5*mLabel3->GetSize();

					mLabel3->SetPose(Pose((flow.Pd(off3) * priDir) + (flow.Sd(off3) * secDir)));
				}
			}
			else
			{
				// | 1 |
				// |   |
				// | 0 |

				mLabel0->SetPose(Pose(-flow.Sd(off0) * secDir));
				mLabel1->SetPose(Pose(flow.Sd(off1) * secDir));
			}
		}
		else
		{
			// |   |
			// | 0 |
			// |   |

			mLabel0->SetPose(Pose(0*m, 0*m, 0*m));
		}
	}
}
