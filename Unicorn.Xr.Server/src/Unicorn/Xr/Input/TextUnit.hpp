#ifndef Unicorn_Xr_Input_TextUnit
#define Unicorn_Xr_Input_TextUnit

namespace Unicorn
{
namespace Xr
{
namespace Input
{
	enum class TextUnit
	{
		Character = 1,	// Left/Right,   Up/Down
		Page = 2,		//    ?/?    , PgUp/PgDown
		Document = 3,   // Home/End  ,    ?/?
	};
}
}
}

#endif
