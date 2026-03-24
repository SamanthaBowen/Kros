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

#include "TextCaret.hpp"

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Gestures/RelativeGrab.hpp"
#include "Kros/XrUi/Widgets/Features/TextFeature.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

TextCaret::TextCaret
(
	Viewer *viewer,
	TextFeatureBase *textFeature,
	const vec<Length, 3> &spacePosition
) :
	TextCaret(viewer, textFeature, textFeature->GetCaretTextPosition(spacePosition))
{
}

TextCaret::TextCaret
(
	Viewer *viewer,
	TextFeatureBase *textFeature,
	any_text_iterator textPosition
) :
	SimpleUiElement("Text Caret"),
	mViewer(viewer),
	mText(textFeature),
	mTextPosition(textPosition),
	mCube(AddChildUnowned(make_unique<Cube>()))
{
	mText->AddCaret(this);
	OnTextPositionChanged();
}

TextCaret::~TextCaret()
{
	RemoveSelf();
}

bool TextCaret::GetGrabTargetableImpl() const
{
	return true;
}

Viewer *TextCaret::GetViewer() const
{
	return mViewer;
}

any_text_iterator TextCaret::GetTextPosition() const
{
	return mTextPosition;
}

any_text_iterator TextCaret::GetOffsetTextPosition(Layout::Direction direction, TextUnit unit) const
{
	return mText->GetOffsetTextPosition(mTextPosition, direction, unit);
}

void TextCaret::RemoveSelf()
{
	StopAttachedSelection();

	if (mText)
	{
		const auto oldText = exchange(mText, nullptr);
		mTextPosition = utf8_view().begin();
		
		if (oldText->mCarets.count(this))
			oldText->RemoveCaret(this);

		mRemoved();
	}
}

void TextCaret::MoveTo(const boost::qvm::vec<Length, 3> &spacePosition)
{
	MoveTo(mText->GetCaretTextPosition(spacePosition));
}

void TextCaret::MoveTo(const Utils::Text::any_text_iterator &textPosition)
{
	mTextPosition = textPosition;
	OnTextPositionChanged();
}

void TextCaret::Move(Layout::Direction direction, TextUnit unit)
{
	MoveTo(GetOffsetTextPosition(direction, unit));
}

void TextCaret::Offset(segment_type segmentType, ssize_t amount)
{
	mTextPosition.offset(segmentType, amount);
	OnTextPositionChanged();
}

void TextCaret::Align(segment_type segmentType)
{
	mTextPosition.align(segmentType);
	OnTextPositionChanged();
}

void TextCaret::Erase(const any_text_iterator &textPosition)
{
	mText->Delete(min(mTextPosition, textPosition), max(mTextPosition, textPosition));
}

void TextCaret::Erase(Layout::Direction direction, TextUnit unit)
{
	Erase(GetOffsetTextPosition(direction, unit));
}

void TextCaret::Insert(const any_text &text)
{
	mText->Insert(mTextPosition, text);
}

TextSelection *TextCaret::GetAttachedSelection()
{
	return mSelection.get();
}

const TextSelection *TextCaret::GetAttachedSelection() const
{
	return mSelection.get();
}

void TextCaret::StartAttachedSelection()
{
	if (!mSelection)
	{
		mSecondaryCaret = make_unique<TextCaret>(mViewer, mText, mTextPosition);

		mSelection = make_unique<TextSelection>(this, mSecondaryCaret.get());
		mText->AddSelection(mSelection.get());
	}
}

void TextCaret::StopAttachedSelection()
{
	if (mSelection)
	{
		// Remove Attached Caret
		const auto carets = mSelection->GetAttachedCarets();

		if (mText)
		{
			if (carets[0] != this)
				mText->RemoveCaret(carets[0]);
			else
				mText->RemoveCaret(carets[1]);

			mText->RemoveSelection(mSelection.get());
		}

		mSelection = nullptr;
		mSecondaryCaret = nullptr;
	}
}

void TextCaret::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
{
	mCube->SetMaterial(newStyle.Model.Material);
}

void TextCaret::HandleThemeChanged()
{
	UpdateSize();
}

void TextCaret::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void TextCaret::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	if (grab->GetViewer() == mViewer)
	{
		if (mGrab)
		{
			if (!mSelection)
				StartAttachedSelection();
			else
				mSelection->GetOppositeCaret(this)->MoveTo(mTextPosition);

			mSelection->GetOppositeCaret(this)->AttachGrab(grab);
		}
		else
			AttachGrab(grab);
	}
}

void TextCaret::AttachGrab(const std::shared_ptr<Gestures::Grab> &grab)
{
	mTargetPosition = GetPosition();
	mGrab = make_shared<RelativeGrab>(grab, GetParent()->GetSpace());

	mGrabUnmadeConnection =
		mGrab->GetAbsolute()->AddUnmadeHandler
		(
			[this]()
			{
				mGrabUnmadeConnection.disconnect();
				mGrabMoveConnection.disconnect();
				mGrab = nullptr;
			}
		);

	mGrabMoveConnection =
		mGrab->AddPoseChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				// HACK: If there is no spatial relation, use default pose.
				OnGrabMoved(o.value_or(Pose()), n.value_or(Pose()));
			}
		);
}

void TextCaret::OnTextPositionChanged()
{
	UpdateSelectedAll();
	SetPosition(mText->GetCaretSpacePosition(mTextPosition));
	UpdateSize();
	mTextPositionChanged(mTextPosition);
}

void TextCaret::UpdateSelectedAll()
{
	if (auto &&selection = mSelection)
	{
		size_t pos0 = selection->mCaret0->mTextPosition.get_codeunit_index();
		size_t pos1 = selection->mCaret1->mTextPosition.get_codeunit_index();
		size_t length = mText->GetEndTextPosition().get_codeunit_index();

		if (pos0 == 0 && pos1 == length)
			selection->mSelectedAll = true;
		else if (pos1 == 0 && pos0 == length)
			selection->mSelectedAll = true;
		else
			selection->mSelectedAll = false;
	}
}

void TextCaret::OnGrabMoved(const Pose &oldPose, const Pose &newPose)
{
	mTargetPosition += (newPose.Position - oldPose.Position);

	mTextPosition = mText->GetCaretTextPosition(mTargetPosition);
	OnTextPositionChanged();
}

void TextCaret::UpdateSize()
{
	if (mText)
	{
		// TODO: Move Caret Depth to Style
		const auto theme = GetTheme();

		if (mText->GetTextDirectionAt(mTextPosition).Orientation == Layout::Orientation::Vertical)
			SetSize(mText->GetFontSize(mTextPosition), theme->GetCaretThickness(), theme->GetCaretDepth());
		else
			SetSize(theme->GetCaretThickness(), mText->GetFontSize(mTextPosition), theme->GetCaretDepth());
	}
}
