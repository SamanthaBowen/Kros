#ifndef Kros_Aux_Input_OisKeyCodeMapping_hpp
#define Kros_Aux_Input_OisKeyCodeMapping_hpp

#include "Kros/Aux/Input/Component.hpp"
#include <OISKeyboard.h>

namespace Kros::Aux::Input
{
	class OisKeyCodeMapping
	{
		public:
			OisKeyCodeMapping();
		private:
			std::unordered_map<Component<void>, OIS::KeyCode> oisKeyCodesByComponent;
			std::unordered_map<OIS::KeyCode, Component<void>> componentsByOisKeyCode;

			void AddMapping(OIS::KeyCode oisKeyCode, Component<void> component);
	};
}

#endif
