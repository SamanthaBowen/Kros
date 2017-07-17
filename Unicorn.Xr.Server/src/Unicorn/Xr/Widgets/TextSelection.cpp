#include "TextSelection.hpp"

#include <stdexcept>

#include "TextSelectionSpan.hpp"
#include "Features/TextFeature.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;

TextSelection::TextSelection(const std::shared_ptr<TextCaret> &caret0, const std::shared_ptr<TextCaret> &caret1) :
	mCaret0(caret0),
	mCaret1(caret1),
	mSelectedAll(false),
	mLineDifference(0)
{
	if (mCaret0->mText != mCaret1->mText)
		throw invalid_argument("Carets must be associated with the same TextFeature.");

	// TODO: Fix MEMORY LEAK due to Circular Reference!
	mSpans.push_front(AddChild(yield_shared(new TextSelectionSpan())));

	mCaret0Moved =
		mCaret0->AddTextPositionChangedHandler
		(
			[this](auto &&n)
			{
				ssize_t lineDifference = n.get_line_index() - mCaret1->mTextPosition.get_line_index();

				if (lineDifference < mLineDifference)
				{
					while (max(lineDifference, ssize_t(0)) < mLineDifference)
					{
						RemoveChild(mSpans.front());
						mSpans.pop_front();
						--mLineDifference;
					}

					while (lineDifference < mLineDifference)
					{
						UpdateSpan0(mSpans.front(), lineDifference);
						mSpans.push_front(AddChild(yield_shared(new TextSelectionSpan())));
						--mLineDifference;
					}
				}
				else if (mLineDifference < lineDifference)
				{
					while (mLineDifference < min(lineDifference, ssize_t(0)))
					{
						RemoveChild(mSpans.front());
						mSpans.pop_front();
						++mLineDifference;
					}

					while (mLineDifference < lineDifference)
					{
						UpdateSpan0(mSpans.front(), lineDifference);
						mSpans.push_front(AddChild(yield_shared(new TextSelectionSpan())));
						++mLineDifference;
					}
				}

				UpdateSpan0(mSpans.front(), lineDifference);
			}
		);

	mCaret1Moved =
		mCaret1->AddTextPositionChangedHandler
		(
			[this](auto &&n)
			{
				ssize_t lineDifference = mCaret0->mTextPosition.get_line_index() - n.get_line_index();

				if (mLineDifference < lineDifference)
				{
					while (mLineDifference < min(lineDifference, ssize_t(0)))
					{
						RemoveChild(mSpans.back());
						mSpans.pop_back();
						++mLineDifference;
					}

					while (mLineDifference < lineDifference)
					{
						UpdateSpan1(mSpans.back(), lineDifference);
						mSpans.push_back(AddChild(yield_shared(new TextSelectionSpan())));
						++mLineDifference;
					}
				}
				else if (lineDifference < mLineDifference)
				{
					while (max(lineDifference, ssize_t(0)) < mLineDifference)
					{
						RemoveChild(mSpans.back());
						mSpans.pop_back();
						--mLineDifference;
					}

					while (lineDifference < mLineDifference)
					{
						UpdateSpan1(mSpans.back(), lineDifference);
						mSpans.push_back(AddChild(yield_shared(new TextSelectionSpan())));
						--mLineDifference;
					}
				}

				UpdateSpan1(mSpans.back(), lineDifference);
			}
		);
}

any_text TextSelection::GetSelected() const
{
	const auto &minPos = min(mCaret0->mTextPosition, mCaret1->mTextPosition);
	const auto &maxPos = max(mCaret0->mTextPosition, mCaret1->mTextPosition);

	return mCaret0->mText->Substring(minPos, maxPos);
}

void TextSelection::DeleteSelected()
{
	const auto &minPos = min(mCaret0->mTextPosition, mCaret1->mTextPosition);
	const auto &maxPos = max(mCaret0->mTextPosition, mCaret1->mTextPosition);

	mCaret0->mText->Delete(minPos, maxPos);
}

array<shared_ptr<TextCaret>, 2> TextSelection::GetAttachedCarets()
{
	return { mCaret0, mCaret1 };
}

shared_ptr<TextCaret> TextSelection::GetOppositeCaret(const shared_ptr<TextCaret> &other)
{
	if (mCaret0 == other)
		return mCaret1;
	else
		return mCaret0;
}

// HACK: Having 2 copies of Update Span just for each Caret is gross. Merge them somehow.

void TextSelection::UpdateSpan0(const std::shared_ptr<TextSelectionSpan> &span, ssize_t newLineDifference)
{
	const auto text = mCaret0->mText;

	any_text_iterator lineCaretT = mCaret0->mTextPosition;

	if (mLineDifference != newLineDifference)
	{
		lineCaretT.align(segment_type::Line);
		lineCaretT.offset(segment_type::Line, mLineDifference - newLineDifference);
	}

	if (0 < mLineDifference)
	{
		auto lineStartT = lineCaretT;
		lineStartT.align(segment_type::Line);
		const auto lineStartS = text->GetCaretSpacePosition(lineStartT);

		if (mLineDifference != newLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		const auto lineCaretS = text->GetCaretSpacePosition(lineCaretT);

		span->SetPosition((lineCaretS + lineStartS) / 2);
		span->SetSize
		(
			abs(X(lineCaretS) - X(lineStartS)),
			text->GetFontSize(lineCaretT),
			GetTheme()->GetCaretThickness()
		);
	}
	else if (mLineDifference == 0)
	{
		if (mLineDifference < newLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		auto lineCaret0S = text->GetCaretSpacePosition(lineCaretT);

		span->SetPosition((lineCaret0S + mCaret1->GetPosition()) / 2);
		span->SetSize
		(
			abs(X(lineCaret0S) - X(mCaret1->GetPosition())),
			text->GetFontSize(lineCaretT),
			GetTheme()->GetCaretThickness()
		);
	}
	else //if (0 < mLineDifference)
	{
		auto lineEndT = lineCaretT;
		lineEndT.align(segment_type::Line);
		lineEndT.offset(segment_type::CodeUnit, lineEndT.get_line().length(segment_type::CodeUnit));
		const auto lineEndS = text->GetCaretSpacePosition(lineEndT);

		const auto lineCaretS = text->GetCaretSpacePosition(lineCaretT);

		span->SetPosition((lineCaretS + lineEndS) / 2);
		span->SetSize
		(
			abs(X(lineCaretS) - X(lineEndS)),
			text->GetFontSize(lineCaretT),
			GetTheme()->GetCaretThickness()
		);
	}
}

void TextSelection::UpdateSpan1(const std::shared_ptr<TextSelectionSpan> &span, ssize_t newLineDifference)
{
	const auto text = mCaret0->mText;

	any_text_iterator lineCaretT = mCaret1->mTextPosition;

	if (mLineDifference != newLineDifference)
	{
		lineCaretT.align(segment_type::Line);
		lineCaretT.offset(segment_type::Line, -(mLineDifference - newLineDifference));
	}

	if (mLineDifference < 0)
	{
		auto lineStartT = lineCaretT;
		lineStartT.align(segment_type::Line);
		const auto lineStartS = text->GetCaretSpacePosition(lineStartT);

		if (mLineDifference != newLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		const auto lineCaretS = text->GetCaretSpacePosition(lineCaretT);

		span->SetPosition((lineCaretS + lineStartS) / 2);
		span->SetSize
		(
			abs(X(lineCaretS) - X(lineStartS)),
			text->GetFontSize(lineCaretT),
			GetTheme()->GetCaretThickness()
		);
	}
	else if (mLineDifference == 0)
	{
		if (newLineDifference < mLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		auto lineCaret0S = text->GetCaretSpacePosition(lineCaretT);

		span->SetPosition((lineCaret0S + mCaret0->GetPosition()) / 2);
		span->SetSize
		(
			abs(X(lineCaret0S) - X(mCaret0->GetPosition())),
			text->GetFontSize(lineCaretT),
			GetTheme()->GetCaretThickness()
		);
	}
	else //if (0 < mLineDifference)
	{
		auto lineEndT = lineCaretT;
		lineEndT.align(segment_type::Line);
		lineEndT.offset(segment_type::CodeUnit, lineEndT.get_line().length(segment_type::CodeUnit));
		const auto lineEndS = text->GetCaretSpacePosition(lineEndT);

		const auto lineCaretS = text->GetCaretSpacePosition(lineCaretT);

		span->SetPosition((lineCaretS + lineEndS) / 2);
		span->SetSize
		(
			abs(X(lineCaretS) - X(lineEndS)),
			text->GetFontSize(lineCaretT),
			GetTheme()->GetCaretThickness()
		);
	}
}
