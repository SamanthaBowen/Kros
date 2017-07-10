#ifndef Unicorn_Utils_Text_text_iterator_hpp
#define Unicorn_Utils_Text_text_iterator_hpp

#include "segment_type.hpp"

#include <boost/type_erasure/operators.hpp>

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	namespace PrimitiveConcepts
	{
		template <typename TextIter>
		struct has_get_codepoint
		{
			static char32_t apply(const TextIter &iter) { return iter.get_codepoint(); }
		};

		// TODO: has_get_character

		template <typename TextIter>
		struct has_offset
		{
			static TextIter &apply(TextIter &iter, segment_type segmentType, size_t amount) { return itr.offset(segmentType, amount); }
		};

		template <typename TextIter>
		struct has_get_codeunit_index
		{
			static size_t apply(const TextIter &iter) { return iter.has_get_codeunit_index(); }
		};

		template <typename TextIter>
		struct has_get_codepoint_index
		{
			static size_t apply(const TextIter &iter) { return iter.has_get_codepoint_index(); }
		};

		template <typename TextIter>
		struct has_get_character_index
		{
			static size_t apply(const TextIter &iter) { return iter.has_get_character_index(); }
		};

		template <typename TextIter>
		struct has_get_line_index
		{
			static size_t apply(const TextIter &iter) { return iter.has_get_line_index(); }
		};

		template <typename TextIter>
		struct has_get_linechar_index
		{
			static size_t apply(const TextIter &iter) { return iter.has_get_linechar_index(); }
		};
	}

	template <typename TextIter>
	struct text_iterator :
		boost::mpl::vector
		<
			copy_constructable<TextIter>,
			equality_comparable<TextIter>,
			PrimitiveConcepts::has_get_codepoint<TextIter>,
			PrimitiveConcepts::has_offset<TextIter>,
			PrimitiveConcepts::has_get_codeunit_index<TextIter>,
			PrimitiveConcepts::has_get_codepoint_index<TextIter>,
			PrimitiveConcepts::has_get_character_index<TextIter>,
			PrimitiveConcepts::has_get_line_index<TextIter>,
			PrimitiveConcepts::has_get_linechar_index<TextIter>
		>
	{};
}
}
}

namespace boost
{
namespace type_erasure
{
	template <typename TextIter, typename Base>
	struct concept_interface<Unicorn::Utils::Text::PrimitiveConcepts::has_get_codepoint<TextIter>, Base, TextIter> :
		Base
	{
		char32_t get_codepoint() const
		{
			return call(Unicorn::Utils::Text::PrimitiveConcepts::has_get_codepoint<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Unicorn::Utils::Text::PrimitiveConcepts::has_offset<TextIter>, Base, TextIter> :
		Base
	{
		as_param<Base, TextIter>::type offset(Unicorn::Utils::Text::segment_type segmentType)
		{
			return call(Unicorn::Utils::Text::PrimitiveConcepts::has_offset<TextIter>(), *this, segmentType);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Unicorn::Utils::Text::PrimitiveConcepts::has_get_codeunit_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_codeunit_index() const
		{
			return call(Unicorn::Utils::Text::PrimitiveConcepts::has_get_codeunit_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Unicorn::Utils::Text::PrimitiveConcepts::has_get_codepoint_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_codepoint_index() const
		{
			return call(Unicorn::Utils::Text::PrimitiveConcepts::has_get_codepoint_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Unicorn::Utils::Text::PrimitiveConcepts::has_get_character_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_character_index() const
		{
			return call(Unicorn::Utils::Text::PrimitiveConcepts::has_get_character_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Unicorn::Utils::Text::PrimitiveConcepts::has_get_line_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_line_index() const
		{
			return call(Unicorn::Utils::Text::PrimitiveConcepts::has_get_line_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Unicorn::Utils::Text::PrimitiveConcepts::has_get_linechar_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_linechar_index() const
		{
			return call(Unicorn::Utils::Text::PrimitiveConcepts::has_get_linechar_index<TextIter>(), *this);
		}
	};
}
}

#endif
