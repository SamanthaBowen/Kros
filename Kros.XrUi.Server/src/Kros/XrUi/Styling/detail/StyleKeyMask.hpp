#ifndef Kros_XrUi_Styling_detail_StyleKeyMask_hpp
#define Kros_XrUi_Styling_detail_StyleKeyMask_hpp

#include <unordered_set>
#include <Kros/Utils/enum_set.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "../StyleTag.hpp"
#include "../StylePseudoTag.hpp"

namespace Kros::XrUi::Styling::detail
{
	struct SimpleStyleKeyMask
	{
		std::unordered_set<StyleTag> Tags;
		Utils::enum_set<StylePseudoTag> PseudoTags;
	};

	struct StyleKeyMask
	{
		SimpleStyleKeyMask Simple;
		Utils::value_ptr<StyleKeyMask> DirectParent;
	};
}

#endif
