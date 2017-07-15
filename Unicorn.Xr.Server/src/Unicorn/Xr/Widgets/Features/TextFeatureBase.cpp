#include "TextFeatureBase.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

void TextFeatureBase::UpdateCarets()
{
	for (auto &&caret : mCarets)
		caret->UpdatePosition();
}

void TextFeatureBase::FixCaretsFromValueChange(size_t oldCharLength, size_t newCharLength)
{
	auto caretsCopy = mCarets;

	for (auto &&caret : caretsCopy)
	{
		if (const auto &selection = caret->GetAttachedSelection())
		{
			const auto carets = selection->GetAttachedCarets();
			size_t pos0 = carets[0]->mTextPosition.get_character_index();
			size_t pos1 = carets[1]->mTextPosition.get_character_index();

			// If full selection.

			if (pos0 == 0 && pos1 == oldLength)
			{
				carets[1]->mTextPosition.offset(segment_type::Character, newCharLength - oldCharLength);
			}
			else if (pos1 == 0 && pos0 == oldLength)
			{
				carets[0]->mTextPosition.offset(segment_type::Character, newCharLength - oldCharLength);
			}
			else
			{
				// TODO: This is completely broken. Check SourceTextIterator for how it handles going out-of-bounds
				//       due to value change.

				// TODO: Readjust, don't discard.
				caret->StopAttachedSelection();
				caret->RemoveSelf();
			}
		}
	}
}
