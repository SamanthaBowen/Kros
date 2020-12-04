#ifndef Unicorn_Utils_Text_segement_type_hpp
#define Unicorn_Utils_Text_segement_type_hpp

namespace Unicorn::Utils::Text
{
	/*!
		\ingroup Unicorn_Cpp_Utils
		\brief The type of text segments.
	*/
	enum class segment_type
	{
		CodeUnit = 0,	//!< Code Unit (smallest unit of text supported by the encoding)
		CodePoint = 1,	//!< Unicode Code Point
		Character = 2,	//!< Character (also called Grapheme Clusters), which sometimes consists of multiple Code Points.
		Line = 4,		//!< Line (separated by line breaks)
	};
}

#endif
