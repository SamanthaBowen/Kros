#include "Unicorn/Xr/Widgets/Features/TextFeature.hpp"
#include "TextCaret.hpp"


using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Viewers;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

TextCaret::TextCaret(const shared_ptr<Viewer> &viewer, const shared_ptr<TextFeatureBase> &textFeature) :
	Widget("Text Caret"),
	mViewer(viewer),
	mText(textFeature),
	mTextPosition(mText->GetCaretTextPosition({{0, 0, 0}}))
{
	mText->AddCaret(static_pointer_cast<TextCaret>(shared_from_this()));
}

shared_ptr<Viewer> TextCaret::GetViewer() const
{
	return mViewer;
}

any_text_iterator TextCaret::GetTextPosition() const
{
	return mTextPosition;
}

void TextCaret::MoveTo(const boost::qvm::vec<double, 3> &spacePosition)
{
	MoveTo(mText->GetCaretTextPosition(spacePosition));
}

void TextCaret::MoveTo(const Utils::Text::any_text_iterator &textPosition)
{
	mTextPosition = textPosition;
	OnTextPositionChanged();
}

void TextCaret::Move(ContentDirection direction, Unit unit)
{
	// TODO: Move
}

void TextCaret::Offset(Utils::Text::segment_type segmentType, ssize_t amount)
{
	mTextPosition.offset(segmentType, amount);
	OnTextPositionChanged();
}

void TextCaret::Delete(ContentDirection direction, Unit unit)
{
	// TODO: Delete
}

void TextCaret::Insert(const any_text &text)
{
	mText->Insert(mTextPosition, text);
}

shared_ptr<TextSelection> TextCaret::GetAttachedSelection() const
{
	return mSelection;
}

void TextCaret::StartAttachedSelection()
{
	if (!mSelection)
	{
		const auto otherCaret = yield_shared(new TextCaret(mViewer, mText));

		otherCaret->MoveTo(mTextPosition);

		mSelection = yield_shared(new TextSelection(static_pointer_cast<TextCaret>(shared_from_this()), otherCaret));
		mText->AddSelection(mSelection);
	}
}

void TextCaret::StopAttachedSelection()
{
	if (mSelection)
	{
		// Remove Attached Caret
		const auto carets = mSelection->GetAttachedCarets();

		if (carets[0].get() != this)
			mText->RemoveCaret(carets[0]);
		else
			mText->RemoveCaret(carets[1]);

		mText->RemoveSelection(mSelection);
		mSelection = nullptr;
	}
}

void TextCaret::OnTextPositionChanged()
{
	SetPosition(mText->GetCaretSpacePosition(mTextPosition));
	// TODO: Set Caret Height
}
