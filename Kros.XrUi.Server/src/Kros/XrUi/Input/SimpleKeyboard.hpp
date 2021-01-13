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
