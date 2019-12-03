#include "OisKeyboard.hpp"

#include <Unicorn/Aux/Input/Components/Generic.hpp>
#include <Unicorn/Aux/Input/Components/Keyboard.hpp>
#include <OgreRoot.h>
#include <OISInputManager.h>

#include "Unicorn/Xr/XrUiSession.hpp"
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
		keyboardBuilder.AddField(key / Ois::Keyboard::Text, U'\0');
	}

	return keyboardBuilder;
}

OisKeyboard::OisKeyboard() :
	SimpleKeyboard(CreateKeyboardBuilder())
{
	const auto oisInputManager = XrUiSession::GetInstance().GetInputManager();
	mOis = static_cast<OIS::Keyboard*>(oisInputManager->createInputObject(OIS::OISKeyboard, true));
	mOis->setGrab(false);

	for (const auto keyComponent : GetDefaultKeys())
	{
		if (const auto oisKey = keyComponent.GetInfo().OisKeyCode)
		{
			Key key;
			key.Click = Access<std::shared_ptr<StorageVariable<bool>>>(keyComponent / Generic::Click).get();
			key.Repeat = Access<std::shared_ptr<SimpleSignal<void>>>(keyComponent / Ois::Keyboard::Repeat).get();
			key.Text = Access<std::shared_ptr<StorageVariable<char32_t>>>(keyComponent / Ois::Keyboard::Text).get();

			key.ClickChangedConnection =
				key.Click->AddValueChangedHandler
				(
					[this, keyComponent](const auto &o, const auto &n) { mKeyClickChanged(keyComponent, o, n); }
				);

			key.RepeatedConnection =
				key.Repeat->AddSignaledHandler([this, keyComponent]() { mKeyRepeated(keyComponent); });

			mKeysByOis.emplace(*oisKey, std::move(key));
		}
	}

	mOis->setEventCallback(this);
	mOis->capture();
	Ogre::Root::getSingleton().addFrameListener(this);
}

OisKeyboard::~OisKeyboard()
{
	Ogre::Root::getSingleton().removeFrameListener(this);

	const auto oisInputManager = XrUiSession::GetInstance().GetInputManager();
	oisInputManager->destroyInputObject(mOis);
}

void OisKeyboard::Update()
{
	mOis->capture();
}

bool OisKeyboard::frameStarted(const Ogre::FrameEvent& evt)
{
	Update();

	return true;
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
