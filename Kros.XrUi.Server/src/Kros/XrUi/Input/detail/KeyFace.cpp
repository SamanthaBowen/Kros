#include "KeyFace.hpp"

#include <boost/signals2/shared_connection_block.hpp>

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::detail;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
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
	UpdateLabelValue(mLabel0, mLabel0SizeChangedConnection, move(lv0));
	UpdateLabelValue(mLabel1, mLabel1SizeChangedConnection, move(lv1));
	UpdateLabelValue(mLabel2, mLabel2SizeChangedConnection, move(lv2));
	UpdateLabelValue(mLabel3, mLabel3SizeChangedConnection, move(lv3));

	UpdateLabelArrangement();

	/*
	boost::signals2::shared_connection_block block0(mLabel0SizeChangedConnection);
	boost::signals2::shared_connection_block block1(mLabel1SizeChangedConnection);
	boost::signals2::shared_connection_block block2(mLabel2SizeChangedConnection);
	boost::signals2::shared_connection_block block3(mLabel3SizeChangedConnection);

	if (mLabel0) mLabel0->SetValue(mLabel0->GetValue());
	if (mLabel1) mLabel1->SetValue(mLabel1->GetValue());
	if (mLabel2) mLabel2->SetValue(mLabel2->GetValue());
	if (mLabel3) mLabel3->SetValue(mLabel3->GetValue());
	*/

	UpdateLabelArrangement();
}

void KeyFace::HandleThemeChanged()
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());
	const auto &theme = GetTheme();

	SizeConstraints sizeConstraints;
	sizeConstraints.Minimum = { 0*m, 0*m, theme->GetCaretDepth() };
	sizeConstraints.Preferred = { 0*m, 0*m, theme->GetCaretDepth() };
	sizeConstraints.Maximum = { infLength, infLength, theme->GetCaretDepth() };

	SetSizeConstraints(sizeConstraints);
}

void KeyFace::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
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

void KeyFace::UpdateLabelValue
(
	unique_ptr<Label> &label,
	boost::signals2::scoped_connection &labelSizeChangedConnection,
	optional<utf8> value
)
{
	if (value)
	{
		if (!label)
		{
			label = AddChildUnowned(make_unique<Label>("Label"));
			label->SetSpecifiedStyle(StyleBlock { TextStyleSpec { /* FontSize= */ 0.75*cm } });
			labelSizeChangedConnection = label->AddSizeChangedHandler([this](auto &&o, auto &&n) { UpdateLabelArrangement(); });
		}

		boost::signals2::shared_connection_block block(labelSizeChangedConnection);

		label->SetValue(*value);
	}
	else if (label)
	{
		RemoveChild(exchange(label, nullptr));
		labelSizeChangedConnection.disconnect();
	}
}

void KeyFace::UpdateLabelArrangement()
{
	boost::signals2::shared_connection_block block0(mLabel0SizeChangedConnection);
	boost::signals2::shared_connection_block block1(mLabel1SizeChangedConnection);
	boost::signals2::shared_connection_block block2(mLabel2SizeChangedConnection);
	boost::signals2::shared_connection_block block3(mLabel3SizeChangedConnection);

	if (mLabel0)
	{
		if (mLabel1)
		{
			mLabel0->SetSpecifiedStyle(StyleBlock { TextStyleSpec { /* FontSize= */ 0.75*cm } });

			const auto sizeHalf = 0.5*GetSize();
			
			const auto flow = GetEffectiveFlow();
			const auto priDir = flow.GetPrimaryDirection();
			const auto priDirVec = priDir.GetUnitVec();
			const auto secDir = flow.GetSecondaryDirection();
			const auto secDirVec = secDir.GetUnitVec();
			
			const auto off0 = sizeHalf - 0.5*mLabel0->GetSize();
			const auto off1 = sizeHalf - 0.5*mLabel1->GetSize();

			if (mLabel2)
			{
				// |1 3|
				// |   |
				// |0 2|

				const auto off2 = sizeHalf - 0.5*mLabel2->GetSize();

				mLabel0->SetPose(Pose((-priDir.dot(off0) * priDirVec) + (-secDir.dot(off0) * secDirVec)));
				mLabel1->SetPose(Pose((-priDir.dot(off1) * priDirVec) + (secDir.dot(off1) * secDirVec)));
				mLabel2->SetPose(Pose((priDir.dot(off2) * priDirVec) + (-secDir.dot(off2) * secDirVec)));

				if(mLabel3)
				{
					const auto off3 = sizeHalf - 0.5*mLabel3->GetSize();

					mLabel3->SetPose(Pose((priDir.dot(off3) * priDirVec) + (secDir.dot(off3) * secDirVec)));
				}
			}
			else
			{
				// | 1 |
				// |   |
				// | 0 |

				mLabel0->SetPose(Pose(-secDir.dot(off0) * secDirVec));
				mLabel1->SetPose(Pose(secDir.dot(off1) * secDirVec));
			}
		}
		else
		{
			// |   |
			// | 0 |
			// |   |

			mLabel0->SetSpecifiedStyle(StyleBlock { TextStyleSpec { /* FontSize= */ 1.75*cm } });
			mLabel0->SetPose(Pose(0*m, 0*m, 0*m));
		}
	}
}
