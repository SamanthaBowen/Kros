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

#ifndef Kros_XrUi_Input_SimpleKeyboard
#define Kros_XrUi_Input_SimpleKeyboard

#include <memory>
#include <unordered_set>

#include <Kros/Aux/Input/Controller.hpp>
#include <Kros/Aux/Input/Components/Generic.hpp>

#include "Kros/XrUi/Sources/WrapperSource.hpp"

namespace Kros::XrUi::Input
{
	class SimpleKeyboard :
		public Aux::Input::Controller
	{
		public:
			/*
			template <typename H>
			boost::signals2::connection AddKeyClickChangedHandler(H &&handler);
			*/
		protected:
			static std::unordered_set<Aux::Input::Component<void>> GetDefaultKeys();

			SimpleKeyboard(ControllerBuilder &&builder);
		private:
			/*
			boost::signals2::signal
			<
				void (Aux::Input::Component<void> key, bool oldValue, bool newValue)
			>
			mKeyClickChanged;
			*/
	};
}

#endif
