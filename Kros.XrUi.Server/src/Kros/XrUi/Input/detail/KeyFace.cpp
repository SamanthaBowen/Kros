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

#include "KeyFace.hpp"

#include <boost/signals2/shared_connection_block.hpp>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"
#include "Kros/XrUi/Sources/StorageSource.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::detail;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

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
	UpdateLabelValueInternal(mLabel0, move(lv0));
	UpdateLabelValueInternal(mLabel1, move(lv1));
	UpdateLabelValueInternal(mLabel2, move(lv2));
	UpdateLabelValueInternal(mLabel3, move(lv3));

	UpdateLabelSizes();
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
	UpdateLabelSizes();
	UpdateLabelArrangement();
}

void KeyFace::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateLabelSizes();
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

void KeyFace::UpdateLabelValueInternal
(
	unique_ptr<Label> &label,
	optional<utf8> value
)
{
	if (value)
	{
		if (!label)
		{
			label = AddChildUnowned(make_unique<Label>("Label"));
			label->SetSpecifiedStyle(StyleBlock { TextStyleSpec { /* FontSize= */ 0.5*cm } });
		}

		label->SetValue(*value);
	}
	else if (label)
		RemoveChild(exchange(label, nullptr));

	UpdateLabelSizes();
	UpdateLabelArrangement();
}

void KeyFace::UpdateLabelSizes()
{
	if (mLabel0)
	{
		if (mLabel1)
			mLabel0->SetSpecifiedStyle(StyleBlock { TextStyleSpec { /* FontSize= */ 0.5*cm } });
		else
			mLabel0->SetSpecifiedStyle(StyleBlock { TextStyleSpec { /* FontSize= */ 1.5*cm } });
	}

	if (mLabel0)
		SetArrangementSize(mLabel0.get(), mLabel0->GetPreferredResolvedArrangementSize());
	if (mLabel1)
		SetArrangementSize(mLabel1.get(), mLabel1->GetPreferredResolvedArrangementSize());
	if (mLabel2)
		SetArrangementSize(mLabel2.get(), mLabel2->GetPreferredResolvedArrangementSize());
	if (mLabel3)
		SetArrangementSize(mLabel3.get(), mLabel3->GetPreferredResolvedArrangementSize());
}

void KeyFace::UpdateLabelArrangement()
{
	if (mLabel0)
	{
		if (mLabel1)
		{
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

			mLabel0->SetPose(Pose(0*m, 0*m, 0*m));
		}
	}
}
