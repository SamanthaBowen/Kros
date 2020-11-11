#ifndef Unicorn_Xr_Input_TestKeyboardBehavior
#define Unicorn_Xr_Input_TestKeyboardBehavior

#include "KeyboardBehavior.hpp"

namespace Unicorn::Xr::Input
{
	/*!
		\brief Default keyboard behavior.
	*/
	class TestKeyboardBehavior :
		public KeyboardBehavior
	{
		public:
			TestKeyboardBehavior();
	};
}

#endif
