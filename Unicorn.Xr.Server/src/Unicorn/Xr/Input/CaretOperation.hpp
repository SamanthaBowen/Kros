#ifndef Unicorn_Xr_Input_CaretOperation_hpp
#define Unicorn_Xr_Input_CaretOperation_hpp

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

namespace Unicorn::Xr::Input
{
	template <typename T>
	struct CaretOperation
	{
		std::shared_ptr<const Widgets::TextCaret> Caret;
		T Value;
	};

	template <>
	struct CaretOperation<void>
	{
		std::shared_ptr<const Widgets::TextCaret> Caret;
	};
}

#endif
