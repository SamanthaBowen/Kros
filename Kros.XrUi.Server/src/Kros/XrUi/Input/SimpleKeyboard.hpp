#ifndef Unicorn_Xr_Input_SimpleKeyboard
#define Unicorn_Xr_Input_SimpleKeyboard

#include <memory>
#include <unordered_set>

#include <Unicorn/Aux/Input/Controller.hpp>
#include <Unicorn/Aux/Input/Components/Generic.hpp>

#include "Unicorn/Xr/Sources/WrapperSource.hpp"

namespace Unicorn::Xr::Input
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
