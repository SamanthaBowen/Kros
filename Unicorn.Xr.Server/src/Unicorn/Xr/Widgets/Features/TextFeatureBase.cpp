#include "TextFeatureBase.hpp"

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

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
