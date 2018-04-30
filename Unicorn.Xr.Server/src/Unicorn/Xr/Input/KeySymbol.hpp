#ifndef Unicorn_Xr_Input_KeySymbol
#define Unicorn_Xr_Input_KeySymbol

#include <OISKeyboard.h>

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
		struct KeySymbolImpl;
	}

	class KeySymbol
	{
		public:
			constexpr KeySymbol(detail::KeySymbolImpl *impl);

			constexpr bool operator ==(KeySymbol rhs) const;
			constexpr bool operator !=(KeySymbol rhs) const;
			size_t hash_code() const;

			Utils::Text::utf8 GetName() const;
			uint8_t GetHidUsageId() const;
			OIS::KeyCode GetOisKeyCode() const;
		private:
			detail::KeySymbolImpl *mImpl;
	};

	constexpr inline KeySymbol::KeySymbol(detail::KeySymbolImpl *impl) :
		mImpl(impl)
	{
	}

	constexpr inline bool KeySymbol::operator ==(KeySymbol rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	constexpr inline bool KeySymbol::operator !=(KeySymbol rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t KeySymbol::hash_code() const
	{
		return std::hash<detail::KeySymbolImpl*>()(mImpl);
	}
}
}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Input::KeySymbol>
	{
		size_t operator()(Unicorn::Xr::Input::KeySymbol obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
