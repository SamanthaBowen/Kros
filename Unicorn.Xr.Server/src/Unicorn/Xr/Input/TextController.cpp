#include "TextController.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Widgets;

TextController::TextController
(
	const shared_ptr<VirtualKeyboard> &keyboard,
	const shared_ptr<KeyboardBehavior> &behavior
) :
	mKeyboard(keyboard),
	mBehavior(behavior),
	mLevel(0)
{
	mKeyboard->AddKeyIsPressedChangedHandler
	(
		[this](auto &&keySymbol, auto &&o, auto &&n)
		{
			if (mCaret)
			{
				if (!o && n)
				{
					if (mBehavior->GetKeys().count(keySymbol))
					{
						const auto &keyLevelBehavior = (*mBehavior)[keySymbol][mLevel];

						keyLevelBehavior.Execute(*this);

						if (keyLevelBehavior.mMaybeClearsLevel)
							mLevel = 0;
					}
					else
						cout << "Keyboard Behavior does not support " << keySymbol.GetName() << " key." << endl;
				}
			}
		}
	);
}

shared_ptr<TextCaret> TextController::GetCaret()
{
	return mCaret;
}

void TextController::SetCaret(const shared_ptr<TextCaret> &caret)
{
	mCaret = caret;
}

void TextController::InvertLevel(uint8_t level)
{
	mLevel = mLevel xor level;
}
