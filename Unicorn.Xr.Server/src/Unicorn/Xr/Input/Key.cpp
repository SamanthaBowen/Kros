#define BOOST_BIND_NO_PLACEHOLDERS

#include "Key.hpp"

#include <functional>

#include "SourceState.hpp"
#include "detail/KeyButton.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Sources;

Key::Key(const shared_ptr<detail::KeyButton> &button, Component<void> component) :
	mButton(button),
	mComponent(component)
{
	mButton->AddIsPressedChangedHandler(bind(&Key::HandleButtonIsPressedChanged, this, _1, _2));
}

shared_ptr<State<const bool>> Key::GetClickState() const
{
	return
		make_shared<SourceState<const bool>>
		(
			make_shared<PropertySource<bool>>
			(
				[key { mButton }]() { return key->GetIsPressed(); },
				nullptr,
				[key { mButton }](auto&& handler)
				{
					return key->AddIsPressedChangedHandler(handler);
				}
			)
		);
}

Component<void> Key::GetComponent() const
{
	return mComponent;
}

bool Key::GetIsPressed() const
{
	return mButton->GetIsPressed();
}

void Key::HandleButtonIsPressedChanged(bool oldValue, bool newValue)
{
	mIsPressedChanged(oldValue, newValue);
}
