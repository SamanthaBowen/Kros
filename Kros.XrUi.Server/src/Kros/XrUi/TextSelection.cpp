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

#include "TextSelection.hpp"

#include <stdexcept>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Widgets/Features/TextFeature.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Widgets;

TextSelection::TextSelection(TextCaret *caret0, TextCaret *caret1) :
	mCaret0(caret0),
	mCaret1(caret1),
	mSelectedAll(false),
	mLineDifference(0)
{
	if (mCaret0->mText != mCaret1->mText)
		throw invalid_argument("Carets must be associated with the same TextFeature.");

	mSpans.push_front(AddChildUnowned(make_unique<TextSelectionSpan>()));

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
						UpdateSpan0(mSpans.front().get(), lineDifference);
						mSpans.push_front(AddChildUnowned(make_unique<TextSelectionSpan>()));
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
						UpdateSpan0(mSpans.front().get(), lineDifference);
						mSpans.push_front(AddChildUnowned(make_unique<TextSelectionSpan>()));
						++mLineDifference;
					}
				}

				UpdateSpan0(mSpans.front().get(), lineDifference);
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
						UpdateSpan1(mSpans.back().get(), lineDifference);
						mSpans.push_back(AddChildUnowned(make_unique<TextSelectionSpan>()));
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
						UpdateSpan1(mSpans.back().get(), lineDifference);
						mSpans.push_back(AddChildUnowned(make_unique<TextSelectionSpan>()));
						--mLineDifference;
					}
				}

				UpdateSpan1(mSpans.back().get(), lineDifference);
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

array<TextCaret*, 2> TextSelection::GetAttachedCarets()
{
	return { mCaret0, mCaret1 };
}

TextCaret *TextSelection::GetOppositeCaret(TextCaret *other)
{
	if (mCaret0 == other)
		return mCaret1;
	else
		return mCaret0;
}

const TextCaret *TextSelection::GetOppositeCaret(const TextCaret *other) const
{
	if (mCaret0 == other)
		return mCaret1;
	else
		return mCaret0;
}

// HACK: Having 2 copies of Update Span just for each Caret is gross. Merge them somehow.

void TextSelection::UpdateSpan0(TextSelectionSpan *span, ssize_t newLineDifference)
{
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

		if (mLineDifference != newLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		SetSpan(span, lineCaretT, lineStartT);
	}
	else if (mLineDifference == 0)
	{
		if (mLineDifference < newLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		SetSpan(span, lineCaretT, mCaret1->mTextPosition);
	}
	else //if (0 < mLineDifference)
	{
		auto lineEndT = lineCaretT;
		lineEndT.align(segment_type::Line);
		lineEndT.offset(segment_type::CodeUnit, lineEndT.get_line().length(segment_type::CodeUnit));

		SetSpan(span, lineCaretT, lineEndT);
	}
}

void TextSelection::UpdateSpan1(TextSelectionSpan *span, ssize_t newLineDifference)
{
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

		if (mLineDifference != newLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		SetSpan(span, lineCaretT, lineStartT);
	}
	else if (mLineDifference == 0)
	{
		if (newLineDifference < mLineDifference)
			lineCaretT.offset(segment_type::CodeUnit, lineCaretT.get_line().length(segment_type::CodeUnit));

		SetSpan(span, lineCaretT, mCaret0->mTextPosition);
	}
	else //if (0 < mLineDifference)
	{
		auto lineEndT = lineCaretT;
		lineEndT.align(segment_type::Line);
		lineEndT.offset(segment_type::CodeUnit, lineEndT.get_line().length(segment_type::CodeUnit));

		SetSpan(span, lineCaretT, lineEndT);
	}
}

void TextSelection::SetSpan(TextSelectionSpan *span, const any_text_iterator &iter0, const any_text_iterator &iter1)
{
	const auto text = mCaret0->mText;
	const auto iter0S = text->GetCaretSpacePosition(iter0);
	const auto iter1S = text->GetCaretSpacePosition(iter1);

	span->SetPosition((iter0S + iter1S) / 2);

	switch (text->GetTextDirectionAt(iter0).Orientation)
	{
		case Layout::Orientation::Vertical:
			span->SetSize
			(
				text->GetFontSize(iter0),
				abs(Y(iter0S) - Y(iter1S)),
				GetTheme()->GetCaretThickness()	// TODO: Move to Style
			);
			break;
		default:
			span->SetSize
			(
				abs(X(iter0S) - X(iter1S)),
				text->GetFontSize(iter0),
				GetTheme()->GetCaretThickness() // TODO: Move to Style
			);
			break;
	}
}
