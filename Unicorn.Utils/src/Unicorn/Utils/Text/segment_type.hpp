#ifndef Unicorn_Utils_Text_segement_type_hpp
#define Unicorn_Utils_Text_segement_type_hpp

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	enum class segment_type
	{
		CodeUnit = 0,
		CodePoint = 1,
		Character = 2,
		Line = 4,
	};
}
}
}

#endif
