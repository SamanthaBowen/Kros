#include "TextSelection.hpp"

#include <stdexcept>
#include "Features/TextFeature.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;

TextSelection::TextSelection(const std::shared_ptr<TextCaret> &caret0, const std::shared_ptr<TextCaret> &caret1) :
	mCaret0(caret0),
	mCaret1(caret1),
	mSelectedAll(false)
{
	if (mCaret0->mText != mCaret1->mText)
		throw invalid_argument("Carets must be associated with the same TextFeature.");

	SetPosition((mCaret0->GetPosition() + mCaret1->GetPosition()) / 2);

	mCaret0Moved =
		mCaret0->AddPoseChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				SetPosition(GetPosition() + (n.Position - o.Position) / 2);
			}
		);

	mCaret1Moved =
		mCaret1->AddPoseChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				SetPosition(GetPosition() + (n.Position - o.Position) / 2);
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
