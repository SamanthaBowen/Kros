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

#include "KeyButton.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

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

KeyButton::KeyButton
(
	optional<utf8> lv0,
	optional<utf8> lv1,
	optional<utf8> lv2,
	optional<utf8> lv3,
	double widthRatio,
	double heightRatio
) :
	WrapperWidget(lv0 ? ("\"" + *lv0 + "\"" " Key Button") : "Unknown Key Button"),
	mFace(unique_ptr<KeyFace>(new KeyFace())),
	mTextLevel0(move(lv0)),
	mTextLevel1(move(lv1)),
	mTextLevel2(move(lv2)),
	mTextLevel3(move(lv3)),
	mTextOverrideSource(make_shared<StorageSource<optional<utf8>>>(nullopt))
{
	mFace->SetLabelValues(mTextLevel0, mTextLevel1, mTextLevel2, mTextLevel3);

	//SetSpecifiedSize(2*cm * widthRatio, 2*cm * heightRatio, SizeLengthSpec::Unspecified);

	mInnerWidget->SetFaceWidget(mFace.get());

	mTextOverrideChangedConnection =
		mTextOverrideSource->AddValueChangedHandler
		(
			[this](const auto &oldOpt, const auto &newOpt)
			{
				if (newOpt and newOpt->has_value())
					mFace->SetLabelValues(move(**newOpt), nullopt, nullopt, nullopt);
				else
					mFace->SetLabelValues(mTextLevel0, mTextLevel1, mTextLevel2, mTextLevel3);
			}
		);
}

shared_ptr<Source<bool>> KeyButton::GetIsToggledSource()
{
	return mInnerWidget->GetIsToggledSource();
}

void KeyButton::SetIsToggledSource(shared_ptr<Sources::Source<bool>> source)
{
	mInnerWidget->SetIsToggledSource(move(source));
}

shared_ptr<Source<optional<utf8>>> KeyButton::GetOverrideLabelSource()
{
	return mTextOverrideSource;
}

void KeyButton::SetOverrideLabel(optional<utf8> overrideLabel)
{
	mTextOverrideSource->SetValue(move(overrideLabel));
}
