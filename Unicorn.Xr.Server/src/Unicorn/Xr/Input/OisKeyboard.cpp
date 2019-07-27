#include "OisKeyboard.hpp"

#include <Unicorn/Aux/Input/Components/Generic.hpp>
#include <Unicorn/Aux/Input/Components/Keyboard.hpp>
#include <OISInputManager.h>

#include "Unicorn/Xr/XrSession.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Sources;

Controller::ControllerBuilder OisKeyboard::CreateKeyboardBuilder()
{
	auto keyboardBuilder = Controller::ControllerBuilder();

	for (const auto key : GetDefaultKeys())
		keyboardBuilder.AddField(key / Generic::Click, false);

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
			auto *const clickSource = Access<std::shared_ptr<StorageState<bool>>>(key / Generic::Click).get();
			mSourcesByOis.emplace(*oisKey, clickSource);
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
	mSourcesByOis.at(arg.key)->SetValue(true);

	return true;
}

bool OisKeyboard::keyReleased(const OIS::KeyEvent &arg)
{
	mSourcesByOis.at(arg.key)->SetValue(false);

	return true;
}

bool OisKeyboard::keyRepeated(const OIS::KeyEvent &arg)
{
	// TODO:

	return true;
}
