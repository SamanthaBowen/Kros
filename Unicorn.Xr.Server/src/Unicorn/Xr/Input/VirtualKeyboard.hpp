#ifndef Unicorn_Xr_Input_VirtualKeyboard
#define Unicorn_Xr_Input_VirtualKeyboard

#include <unordered_map>
#include <list>
#include <Unicorn/Aux/Input/Component.hpp>

#include "Key.hpp"
#include "SimpleKeyboard.hpp"

#include "Unicorn/Xr/Widgets/WrapperWidget.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"

namespace Unicorn::Xr::Input
{
	namespace detail
	{
		class KeyButton;
	}

	class VirtualKeyboard :
		public Widgets::WrapperWidget<Widgets::Containers::LinearPanel>,
		public SimpleKeyboard
	{
		public:
			VirtualKeyboard();
		private:
			static Controller::ControllerBuilder CreateKeyboardBuilder();

			std::unordered_map<Aux::Input::Component<void>, std::array<std::optional<Utils::Text::utf8>, 4>> mKeyLabels;

			void SetupKeyLabels();
			void SetupKeys();

			void CreateKeyLabel
			(
				Aux::Input::Component<void> component,
				std::optional<Utils::Text::utf8> l0 = std::nullopt,
				std::optional<Utils::Text::utf8> l1 = std::nullopt,
				std::optional<Utils::Text::utf8> l2 = std::nullopt,
				std::optional<Utils::Text::utf8> l3 = std::nullopt
			);

			std::unique_ptr<detail::KeyButton> CreateKey(Aux::Input::Component<void> component, float widthRatio = 1, float heightRatio = 1);
	};
}

#endif
