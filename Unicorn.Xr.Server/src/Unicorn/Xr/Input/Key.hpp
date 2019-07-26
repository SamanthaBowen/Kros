#ifndef Unicorn_Xr_Input_Key
#define Unicorn_Xr_Input_Key

#include <boost/signals2/signal.hpp>
#include <Unicorn/Aux/Input/State.hpp>
#include <Unicorn/Aux/Input/Components/Keyboard.hpp>

namespace Unicorn::Xr::Input
{
	class VirtualKeyboard;

	namespace detail
	{
		class KeyButton;
	}

	class Key
	{
		friend class VirtualKeyboard;

		public:
			Key(const std::shared_ptr<detail::KeyButton> &button, Aux::Input::Component<void> component);

			Aux::Input::Component<void> GetComponent() const;
			std::shared_ptr<Aux::Input::State<const bool>> GetClickState() const;
			bool GetIsPressed() const;

			template <typename H>
			boost::signals2::connection AddIsPressedChangedHandler(H &&handler)
			{
				return mIsPressedChanged.connect(std::forward<H>(handler));
			}
		private:
			std::shared_ptr<detail::KeyButton> mButton;
			boost::signals2::signal<void (bool oldIsPressed, bool newIsPressed)> mIsPressedChanged;

			Aux::Input::Component<void> mComponent;

			void HandleButtonIsPressedChanged(bool oldValue, bool newValue);
	};
}

#endif
