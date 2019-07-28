#include "OisKeyboard.hpp"

#include <Unicorn/Aux/Input/Components/Generic.hpp>
#include <Unicorn/Aux/Input/Components/Keyboard.hpp>
#include <OISInputManager.h>

#include "Unicorn/Xr/XrSession.hpp"
#include "Unicorn/Xr/Input/Components/Ois.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Components;
using namespace Unicorn::Xr::Sources;

Controller::ControllerBuilder OisKeyboard::CreateKeyboardBuilder()
{
	auto keyboardBuilder = Controller::ControllerBuilder();

	for (const auto key : GetDefaultKeys())
	{
		keyboardBuilder.AddField(key / Generic::Click, false);
		keyboardBuilder.AddField(key / Ois::Keyboard::Repeat);
	}

	return keyboardBuilder;
}

OisKeyboard::OisKeyboard() :
	SimpleKeyboard(CreateKeyboardBuilder())
{
	const auto oisInputManager = XrSession::GetInstance().GetInputManager();
	mOis = static_cast<OIS::Keyboard*>(oisInputManager->createInputObject(OIS::OISKeyboard, true));
	mOis->setGrab(false);

	for (const auto key : GetDefaultKeys())
	{
		if (const auto oisKey = key.GetInfo().OisKeyCode)
		{
			Key keySources;
			keySources.Click = Access<std::shared_ptr<StorageState<bool>>>(key / Generic::Click).get();
			keySources.Repeat = Access<std::shared_ptr<SimpleSignal<void>>>(key / Ois::Keyboard::Repeat).get();
			keySources.Text = Access<std::shared_ptr<StorageState<char32_t>>>(key / Ois::Keyboard::Text).get();

			mKeysByOis.emplace(*oisKey, keySources);
		}
	}

	mOis->capture();
	mOis->setEventCallback(this);
}

OisKeyboard::~OisKeyboard()
{
	const auto oisInputManager = XrSession::GetInstance().GetInputManager();
	oisInputManager->destroyInputObject(mOis);
}

void OisKeyboard::Update()
{
	mOis->capture();
}

bool OisKeyboard::keyPressed(const OIS::KeyEvent &arg)
{
	mKeysByOis.at(arg.key).Text->SetValue(char32_t(arg.text));
	mKeysByOis.at(arg.key).Click->SetValue(true);

	return true;
}

bool OisKeyboard::keyReleased(const OIS::KeyEvent &arg)
{
	mKeysByOis.at(arg.key).Click->SetValue(false);

	return true;
}

bool OisKeyboard::keyRepeated(const OIS::KeyEvent &arg)
{
	mKeysByOis.at(arg.key).Text->SetValue(char32_t(arg.text));
	mKeysByOis.at(arg.key).Repeat->Signal();

	return true;
}
