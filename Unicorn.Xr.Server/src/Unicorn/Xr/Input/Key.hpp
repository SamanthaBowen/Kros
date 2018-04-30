#ifndef Unicorn_Xr_Input_Key
#define Unicorn_Xr_Input_Key

#include <boost/signals2/signal.hpp>

#include "KeySymbol.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Input
{
	class VirtualKeyboard;

	namespace detail
	{
		class Key;
	}

	class Key
	{
		friend class VirtualKeyboard;

		public:
			Key(const std::shared_ptr<detail::Key> &button);

			KeySymbol GetSymbol() const;
			bool GetIsPressed() const;

			template <typename H>
			boost::signals2::connection AddIsPressedChangedHandler(H &&handler)
			{
				return mIsPressedChanged.connect(std::forward<H>(handler));
			}
		private:
			std::shared_ptr<detail::Key> mButton;
			boost::signals2::signal<void (bool oldIsPressed, bool newIsPressed)> mIsPressedChanged;

			KeySymbol mSymbol;

			void HandleButtonIsPressedChanged(bool oldValue, bool newValue);
	};
}
}
}

#endif
