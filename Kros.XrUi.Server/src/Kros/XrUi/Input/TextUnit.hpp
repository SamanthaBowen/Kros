#ifndef Kros_XrUi_Input_TextUnit
#define Kros_XrUi_Input_TextUnit

namespace Kros::XrUi::Input
{
	enum class TextUnit
	{
		Character = 1,	// Left/Right,   Up/Down
		Page = 2,		//    ?/?    , PgUp/PgDown
		Document = 3,   // Home/End  ,    ?/?
	};
}

#endif
