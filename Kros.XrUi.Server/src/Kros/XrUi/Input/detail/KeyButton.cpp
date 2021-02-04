#include "KeyButton.hpp"

#include "Kros/XrUi/Reference/Metric.hpp"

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
	double heightRatio,
	double widthRatio
) :
	Widget(lv0 ? ("\"" + *lv0 + "\"" " Key Button") : "Unknown Key Button"),
	mFace(unique_ptr<KeyFace>(new KeyFace())),
	mInner(AddChildUnowned(make_unique<ToggleableHoldButton>())),
	mTextLevel0(move(lv0)),
	mTextLevel1(move(lv1)),
	mTextLevel2(move(lv2)),
	mTextLevel3(move(lv3)),
	mTextOverrideSource(make_shared<StorageSource<optional<utf8>>>(nullopt))
{
	mFace->SetLabelValues(mTextLevel0, mTextLevel1, mTextLevel2, mTextLevel3);

	SetPreferredSize(2*cm * heightRatio, 2*cm * widthRatio, 0*cm);

	//mInner->SetIsAutoSized(false);
	mInner->SetFaceWidget(mFace.get());

	mInner->AddSizeConstraintsChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			SetMinimumSize(n.Minimum);
			SetMaximumSize(n.Maximum);
		}
	);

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
	return mInner->GetIsToggledSource();
}

void KeyButton::SetIsToggledSource(shared_ptr<Sources::Source<bool>> source)
{
	mInner->SetIsToggledSource(move(source));
}

shared_ptr<Source<optional<utf8>>> KeyButton::GetOverrideLabelSource()
{
	return mTextOverrideSource;
}

void KeyButton::SetOverrideLabel(optional<utf8> overrideLabel)
{
	mTextOverrideSource->SetValue(move(overrideLabel));
}

void KeyButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInner->SetSpecifiedStyle
	(
		StyleBlock
		{
			//Styling::ColorStyleSpec(newStyle.Colors),
			//Styling::ModelStyleSpec(newStyle.Model),
			//Styling::TextStyleSpec(newStyle.Texts),
			Styling::ButtonStyleSpec(newStyle.Buttons)
		}
	);
}

void KeyButton::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mInner->SetSize(newSize);
}
