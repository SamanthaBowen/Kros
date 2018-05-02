#ifndef Unicorn_Xr_Input_VirtualKeyboard
#define Unicorn_Xr_Input_VirtualKeyboard

#include <unordered_map>
#include <list>

#include "Key.hpp"

#include "Unicorn/Xr/Widgets/WrapperWidget.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Input
{
	namespace detail
	{
		class Key;
	}

	class VirtualKeyboard :
		public Widgets::WrapperWidget<Widgets::Containers::LinearPanel>
	{
		public:
			VirtualKeyboard();

			template <typename H>
			boost::signals2::connection AddKeyIsPressedChangedHandler(H &&handler)
			{
				return mKeyIsPressedChanged.connect(std::forward<H>(handler));
			}
		private:
			boost::signals2::signal<void (KeySymbol key, bool oldValue, bool newValue)> mKeyIsPressedChanged;

			std::unordered_map<KeySymbol, std::array<std::optional<Utils::Text::utf8>, 4>> mKeyLabels;
			std::list<Key> mKeys;

			void SetupKeyLabels();
			void SetupKeys();

			void CreateKeyLabel
			(
				KeySymbol symbol,
				std::optional<Utils::Text::utf8> l0 = std::nullopt,
				std::optional<Utils::Text::utf8> l1 = std::nullopt,
				std::optional<Utils::Text::utf8> l2 = std::nullopt,
				std::optional<Utils::Text::utf8> l3 = std::nullopt
			);

			std::shared_ptr<detail::Key> CreateKey(KeySymbol symbol, float widthRatio = 1, float heightRatio = 1);
	};
}
}
}

#endif
