#include "TextEditing.hpp"

using std;

using Unicorn::Utils::Text;

using Unicorn::Xr::Widgets;
using Unicorn::Xr::Widgets::detail;

shared_ptr<TextCaret> TextEditing::CreateCaret(const any_text_iterator &itr)
{
	// TODO: ?
}

void TextEditing::Insert(const any_text_iterator &itr, const any_text &text)
{
	for (auto &&caret : mCarets)
	{
		if (itr <= caret->mPosition)
			caret->mPosition.offset(segment_type::Character, text.length(segment_type::Character));
	}
}

void TextEditing::Delete(const any_text_iterator &begin, const any_text_iterator &end)
{
	for (auto &&caret : mCarets)
	{
		if (end <= caret->mPosition)
			caret->mPosition.offset(segment_type::Character, begin.get_character_index() - end.get_character_index());
		else if (begin <= caret->mPosition)
			caret->mPosition = begin;
	}
}
