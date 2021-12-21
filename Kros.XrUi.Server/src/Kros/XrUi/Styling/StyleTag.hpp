#ifndef Kros_XrUi_Styling_StyleTag_hpp
#define Kros_XrUi_Styling_StyleTag_hpp

#include <string>

namespace Kros::XrUi::Styling
{
	/*!
		\brief A tag attached to and removed from a StylableEntity manually.

		This is analogous to CSS's class.
	*/
	enum class StyleTag
	{
		// Standard Analogs
		Header1,
		// Other
		Accent,
	};
	
	inline std::string to_string(StyleTag tag)
	{
		switch (tag)
		{
			case StyleTag::Header1:
				return "header-1";
			case StyleTag::Accent:
				return "accent";
		}
	}
}

#endif
