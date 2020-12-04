#ifndef Unicorn_Xr_Styling_StyleTag_hpp
#define Unicorn_Xr_Styling_StyleTag_hpp

namespace Unicorn::Xr::Styling
{
	/*!
		\brief A tag attached to and removed from a StylableEntity manually.

		This is analogous to CSS's class.
	*/
	enum class StyleTag
	{
		Accent,
	};
	
	inline std::string to_string(StyleTag tag)
	{
		switch (tag)
		{
			case StyleTag::Accent:
				return "accent";
		}
	}
}

#endif
