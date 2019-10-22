#ifndef Unicorn_Xr_Styling_StyleTag_hpp
#define Unicorn_Xr_Styling_StyleTag_hpp

namespace Unicorn::Xr::Styling
{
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
