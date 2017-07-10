#include "TextCaret.hpp"

using namespace std;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Viewers;
using namespace Unicorn::Xr::Widgets;

shared_ptr<Viewer> TextCaret::GetViewer() const
{
	return mViewer;
}

void TextCaret::Move(ContentDirection direction, Unit unit)
{
	// TODO: Move
}

void TextCaret::Delete(ContentDirection direction, Unit unit)
{
	// TODO: Delete
}

void TextCaret::Insert(const any_text &text)
{
	mText->Insert(mPosition, text);
}

shared_ptr<TextSelection> TextCaret::GetAttachedSelection() const
{
	return mSelection;
}

void TextCaret::StartAttachedSelection()
{
	if (!mSelection)
	{
		// TODO: Make Selection
	}
}

void TextCaret::StopAttachedSelection()
{
	if (mSelection)
	{
		// TODO: Remove Selection
		mSelection = nullptr;
	}
}
