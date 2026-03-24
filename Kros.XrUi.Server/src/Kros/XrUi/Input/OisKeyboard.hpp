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

#ifndef Kros_XrUi_Input_OisKeyboard
#define Kros_XrUi_Input_OisKeyboard

/*
#include <unordered_map>

#include <OgreFrameListener.h>
#include <OISKeyboard.h>

#include "SimpleKeyboard.hpp"

namespace Kros::XrUi::Input
{
	//! \brief Keyboard controller implemented using OIS (Object oriented Input System).
	class OisKeyboard :
		public SimpleKeyboard,
		private Ogre::FrameListener,
		private OIS::KeyListener
	{
		public:
			OisKeyboard();
			~OisKeyboard();

			template <typename H>
			boost::signals2::connection AddKeyClickChangedHandler(H &&handler);

			template <typename H>
			boost::signals2::connection AddKeyRepeatedHandler(H &&handler);
		private:
			static Controller::ControllerBuilder CreateKeyboardBuilder();

			struct Key
			{
				Aux::Input::Variables::StorageVariable<bool> *Click;
				Aux::Input::SimpleSignal<void> *Repeat;
				Aux::Input::Variables::StorageVariable<char32_t> *Text;

				boost::signals2::scoped_connection ClickChangedConnection;
				boost::signals2::scoped_connection RepeatedConnection;
			};

			OIS::Keyboard *mOis;
			std::unordered_map<OIS::KeyCode, Key> mKeysByOis;

			boost::signals2::signal
			<
				void (Aux::Input::Component<void> key, bool oldValue, bool newValue)
			>
			mKeyClickChanged;

			boost::signals2::signal<void (Aux::Input::Component<void> key)> mKeyRepeated;

			virtual bool frameStarted(const Ogre::FrameEvent& evt) override;

			virtual bool keyPressed(const OIS::KeyEvent &arg) override;
			virtual bool keyReleased(const OIS::KeyEvent &arg) override;
			virtual bool keyRepeated(const OIS::KeyEvent &arg) override;

			void Update();
	};

	template <typename H>
	boost::signals2::connection OisKeyboard::AddKeyClickChangedHandler(H &&handler)
	{
		return mKeyClickChanged.connect(std::forward<H>(handler));
	}

	template <typename H>
	boost::signals2::connection OisKeyboard::AddKeyRepeatedHandler(H &&handler)
	{
		return mKeyRepeated.connect(std::forward<H>(handler));
	}
}
*/

#endif
