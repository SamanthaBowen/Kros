/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

/*
#include "OisKeyboard.hpp"

#include <Kros/Aux/Input/Components/Generic.hpp>
#include <Kros/Aux/Input/Components/Keyboard.hpp>
#include <OgreRoot.h>
#include <OISInputManager.h>

#include "Kros/XrUi/XrUiSession.hpp"
#include "Kros/XrUi/Input/Components/Ois.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;
using namespace Kros::Aux::Input::Variables;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Components;
using namespace Kros::XrUi::Sources;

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
	if (mKeysByOis.count(arg.key))
	{
		mKeysByOis.at(arg.key).Text->SetValue(char32_t(arg.text));
		mKeysByOis.at(arg.key).Click->SetValue(true);
	}
	else
		cout << "Unregistered OIS Key: " << arg.key << endl;

	return true;
}

bool OisKeyboard::keyReleased(const OIS::KeyEvent &arg)
{
	if (mKeysByOis.count(arg.key))
		mKeysByOis.at(arg.key).Click->SetValue(false);

	return true;
}

bool OisKeyboard::keyRepeated(const OIS::KeyEvent &arg)
{
	if (mKeysByOis.count(arg.key))
	{
		mKeysByOis.at(arg.key).Text->SetValue(char32_t(arg.text));
		mKeysByOis.at(arg.key).Repeat->Signal();
	}

	return true;
}
*/
