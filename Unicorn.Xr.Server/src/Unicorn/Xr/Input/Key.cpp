#define BOOST_BIND_NO_PLACEHOLDERS

#include "Key.hpp"

#include <functional>
#include "detail/Key.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Xr::Input;

Key::Key(const shared_ptr<detail::Key> &button) :
	mButton(button),
	mSymbol(nullptr)
{
	mButton->AddIsPressedChangedHandler(bind(&Key::HandleButtonIsPressedChanged, this, _1, _2));
}

KeySymbol Key::GetSymbol() const
{
	return mSymbol;
}

bool Key::GetIsPressed() const
{
	return mButton->GetIsPressed();
}

void Key::HandleButtonIsPressedChanged(bool oldValue, bool newValue)
{
	mIsPressedChanged(oldValue, newValue);
}
