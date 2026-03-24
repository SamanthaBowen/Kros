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

#include "TextFeatureBase.hpp"

#include "Kros/XrUi/TextCaret.hpp"

using namespace std;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

TextFeatureBase::~TextFeatureBase()
{
	const auto carets = move(mCarets);

	for (auto &&caret : carets)
		caret->RemoveSelf();
}

void TextFeatureBase::UpdateCarets()
{
	for (auto &&caret : mCarets)
		caret->OnTextPositionChanged();
}

void TextFeatureBase::FixCaretsFromValueChange(size_t oldCodeunitLength, size_t newCodeunitLength)
{
	auto caretsCopy = mCarets;

	for (auto &&caret : caretsCopy)
	{
		if (const auto &selection = caret->GetAttachedSelection())
		{
			const auto carets = selection->GetAttachedCarets();

			size_t pos0 = carets[0]->mTextPosition.get_codeunit_index();
			size_t pos1 = carets[1]->mTextPosition.get_codeunit_index();

			// If full selection.

			if (selection->mSelectedAll)
			{
				if (pos0 <= pos1)
					carets[1]->mTextPosition.offset(segment_type::CodeUnit, newCodeunitLength - pos1);
				else
					carets[0]->mTextPosition.offset(segment_type::CodeUnit, newCodeunitLength - pos0);
			}
			else
			{
				// TODO: Readjust, don't discard.
				caret->RemoveSelf();
			}
		}
	}
}

void TextFeatureBase::AddCaret(TextCaret *caret)
{
	mCarets.insert(caret);
}

void TextFeatureBase::RemoveCaret(TextCaret *caret)
{
	mCarets.erase(caret);
	caret->RemoveSelf();
}

void TextFeatureBase::AddSelection(TextSelection *selection)
{
}

void TextFeatureBase::RemoveSelection(TextSelection *selection)
{
}
