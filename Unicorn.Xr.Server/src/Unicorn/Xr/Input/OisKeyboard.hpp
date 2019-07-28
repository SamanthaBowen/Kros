#ifndef Unicorn_Xr_Input_OisKeyboard
#define Unicorn_Xr_Input_OisKeyboard

#include <unordered_map>
#include <OISKeyboard.h>

#include "SimpleKeyboard.hpp"

namespace Unicorn::Xr::Input
{
	class OisKeyboard :
		public SimpleKeyboard,
		private OIS::KeyListener
	{
		public:
			OisKeyboard();
			~OisKeyboard();

			void Update();
		private:
			static Controller::ControllerBuilder CreateKeyboardBuilder();

			struct Key
			{
				Aux::Input::StorageState<bool> *Click;
				Aux::Input::SimpleSignal<void> *Repeat;
				Aux::Input::StorageState<char32_t> *Text;
			};

			OIS::Keyboard *mOis;
			std::unordered_map<OIS::KeyCode, Key> mKeysByOis;

			virtual bool keyPressed(const OIS::KeyEvent &arg) override;
			virtual bool keyReleased(const OIS::KeyEvent &arg) override;
			virtual bool keyRepeated(const OIS::KeyEvent &arg) override;
	};
}

#endif
