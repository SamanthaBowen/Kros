#ifndef Unicorn_Utils_Text_utf_hpp
#define Unicorn_Utils_Text_utf_hpp

#include <config.hpp>

#include <locale>
#include <string>

#include <boost/locale/encoding_utf.hpp>
#include <boost/locale/utf.hpp>
#include <boost/optional/optional.hpp>

#include "segment_type.hpp"
#include "detail/text_base.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	class utf8;
	class utf32;

	/*!
		\brief An explicitly UTF-8 string that can be implicitly converted to other encodings.
	*/
	class utf8 :
		public detail::text_base<std::string>
	{
		friend utf8 operator +(const utf8 &lhs, const utf8 &rhs);
		friend utf8 operator +(const utf8 &lhs, const char *rhs);
		friend utf8 operator +(const utf8 &lhs, char rhs);
		friend utf8 operator +(const char *lhs, const utf8 &rhs);
		friend utf8 operator +(char lhs, const utf8 &rhs);
		friend utf8 operator +=(utf8 &lhs, const utf8 &rhs);
		friend utf8 operator +=(utf8 &lhs, const char *rhs);

		public:
			class text_iterator
			{
				friend class utf8;

				public:
					bool operator ==(const text_iterator &rhs) const;
					bool operator !=(const text_iterator &rhs) const;
					bool operator <(const text_iterator &rhs) const;
					bool operator <=(const text_iterator &rhs) const;

					size_t hash_code() const;

					char32_t get_codepoint() const;
					utf8 get_character() const;
					utf8 get_line() const;

					text_iterator &offset(segment_type type, ssize_t amount);
					text_iterator &align(segment_type type);

					size_t get_codeunit_index() const;
					size_t get_codepoint_index() const;
					size_t get_character_index() const;
					size_t get_line_index() const;
					size_t get_linechar_index() const;
				private:
					const std::string *mStr;
					std::string::size_type mCodeUnitIndex;

					text_iterator(const std::string *str, std::string::size_type codeUnitIndex);
			};

			template <size_t N>
			utf8(const char (&data)[N]) :
				text_base(data)
			{
			}

			template <typename Itr>
			utf8(Itr &&first, Itr &&last) :
				text_base(std::forward<Itr>(first), std::forward<Itr>(last))
			{
			}

			utf8() = default;
			utf8(std::string &&data);	//!< \brief Move Construct from Basic char String (assumes each char is a UTF-8 code unit)
			utf8(const utf32 &u32);		//!< \brief Implicit Convert from UTF-32
			utf8(std::initializer_list<char> l);
			utf8(const char *s, size_t count);
			utf8(const char *s);
			utf8(const utf8::text_iterator &begin, const utf8::text_iterator &end);
			utf8(utf8::text_iterator &&begin, utf8::text_iterator &&end);

			size_t length(segment_type segmentType) const;
			text_iterator begin() const;
			text_iterator end() const;
			utf8 substr(const text_iterator &first, const text_iterator &last) const;
			text_iterator insert(const text_iterator &itr, const utf8 &text);
			text_iterator erase(const text_iterator &first, const text_iterator &last);
	};

	/*!
		\brief An explicitly UTF-32 string that can be implicitly converted to other encodings.
	*/
	class utf32 :
		public detail::text_base<std::u32string>
	{
		friend utf32 operator +(const utf32 &lhs, const utf32 &rhs);
		friend utf32 operator +(const utf32 &lhs, const char32_t *rhs);
		friend utf32 operator +(const utf32 &lhs, char32_t rhs);
		friend utf32 operator +(const char32_t *lhs, const utf32 &rhs);
		friend utf32 operator +(char32_t lhs, const utf32 &rhs);
		friend utf32 operator +=(utf32 &lhs, const utf32 &rhs);
		friend utf32 operator +=(utf32 &lhs, const char32_t *rhs);

		public:
			class text_iterator
			{
				friend class utf32;

				public:
					bool operator ==(const text_iterator &rhs) const;
					bool operator !=(const text_iterator &rhs) const;
					bool operator <(const text_iterator &rhs) const;
					bool operator <=(const text_iterator &rhs) const;

					char32_t get_codepoint() const;
					utf32 get_character() const;
					utf32 get_line() const;

					text_iterator &offset(segment_type type, ssize_t amount);
					text_iterator &align(segment_type type);

					size_t get_codeunit_index() const;
					size_t get_codepoint_index() const;
					size_t get_character_index() const;
					size_t get_line_index() const;
					size_t get_linechar_index() const;
				private:
					const std::u32string *const mStr;
					std::u32string::size_type mCodeUnitIndex;

					text_iterator(const std::u32string *str, std::u32string::size_type codeUnitIndex);
			};

			template <size_t N>
			utf32(const char32_t (&data)[N]) :
				text_base(data)
			{
			}

			template <typename Itr>
			utf32(Itr first, Itr last) :
				text_base(first, last)
			{
			}

			utf32() = default;
			utf32(std::u32string &&data);	//!< \brief Move Construct from Basic char32_t String (assumes each char32_t is a UTF-32 code unit)
			utf32(const utf8 &u8);			//!< \brief Implicit Convert from UTF-8
			utf32(std::initializer_list<char32_t> l);
			utf32(const char32_t *s, size_t count);
			utf32(const char32_t *s);

			size_t length(segment_type segmentType) const;
			text_iterator begin() const;
			text_iterator end() const;
			utf32 substr(const text_iterator &first, const text_iterator &last) const;
			text_iterator insert(const text_iterator &itr, const utf32 &text);
			text_iterator erase(const text_iterator &first, const text_iterator &last);
	};

	inline utf8 operator +(const utf8 &lhs, const utf8 &rhs)
	{
		return lhs.mData + rhs.mData;
	}

	inline utf8 operator +(const utf8 &lhs, const char *rhs)
	{
		return lhs.mData + rhs;
	}

	inline utf8 operator +(const utf8 &lhs, char rhs)
	{
		return lhs.mData + rhs;
	}

	inline utf8 operator +(const char *lhs, const utf8 &rhs)
	{
		return lhs + rhs.mData;
	}

	inline utf8 operator +(char lhs, const utf8 &rhs)
	{
		return lhs + rhs.mData;
	}

	inline utf8 operator +=(utf8 &lhs, const utf8 &rhs)
	{
		lhs.mData += rhs.mData;
		return lhs;
	}

	inline utf8 operator +=(utf8 &lhs, const char *rhs)
	{
		lhs.mData += rhs;
		return lhs;
	}

	inline utf32 operator +(const utf32 &lhs, const utf32 &rhs)
	{
		return lhs.mData + rhs.mData;
	}

	inline utf32 operator +(const utf32 &lhs, const char32_t *rhs)
	{
		return lhs.mData + rhs;
	}

	inline utf32 operator +(const utf32 &lhs, char32_t rhs)
	{
		return lhs.mData + rhs;
	}

	inline utf32 operator +(const char32_t *lhs, const utf32 &rhs)
	{
		return lhs + rhs.mData;
	}

	inline utf32 operator +(char32_t lhs, const utf32 &rhs)
	{
		return lhs + rhs.mData;
	}

	inline utf32 operator +=(utf32 &lhs, const utf32 &rhs)
	{
		lhs.mData += rhs.mData;
		return lhs;
	}

	inline utf32 operator +=(utf32 &lhs, const char32_t *rhs)
	{
		lhs.mData += rhs;
		return lhs;
	}

	inline utf8::utf8(std::string &&data) :
		text_base(std::move(data))
	{
	}

	inline utf8::utf8(const utf32 &u32) :
		text_base(boost::locale::conv::utf_to_utf<char, char32_t>(u32))
	{
	}

	inline utf8::utf8(std::initializer_list<char> l) :
		text_base(l)
	{
	}

	inline utf8::utf8(const char *s, size_t count) :
		text_base(s, count)
	{
	}

	inline utf8::utf8(const char *s) :
		text_base(s)
	{
	}

	inline utf8::utf8(const utf8::text_iterator &begin, const utf8::text_iterator &end) :
		utf8(begin.mStr->data() + begin.mCodeUnitIndex, end.mStr->data() + end.mCodeUnitIndex)
	{
	}

	inline utf8::utf8(utf8::text_iterator &&begin, utf8::text_iterator &&end) :
		utf8(begin.mStr->data() + begin.mCodeUnitIndex, end.mStr->data() + end.mCodeUnitIndex)
	{
	}

	inline utf8::text_iterator utf8::begin() const
	{
		return text_iterator(&mData, 0);
	}

	inline utf8::text_iterator utf8::end() const
	{
		return text_iterator(&mData, mData.size());
	}

	inline utf32::utf32(std::u32string &&data) :
		text_base(std::move(data))
	{
	}

	inline utf32::utf32(const utf8 &u8)  :
		text_base(boost::locale::conv::utf_to_utf<char32_t, char>(u8))
	{
	}

	inline utf32::utf32(std::initializer_list<char32_t> l) :
		text_base(l)
	{
	}

	inline utf32::utf32(const char32_t *s, size_t count) :
		text_base(s, count)
	{
	}

	inline utf32::utf32(const char32_t *s) :
		text_base(s)
	{
	}

	inline utf32::text_iterator utf32::begin() const
	{
		return text_iterator(&mData, 0);
	}

	inline utf32::text_iterator utf32::end() const
	{
		return text_iterator(&mData, mData.size());
	}
}
}
}

namespace std
{
	template<>
	struct hash<Unicorn::Utils::Text::utf8>
	{
		std::size_t operator()(const Unicorn::Utils::Text::utf8 &obj) const
		{
			return obj.hash_code();
		}
	};
}

namespace std
{
	template<>
	struct hash<Unicorn::Utils::Text::utf8::text_iterator>
	{
		std::size_t operator()(const Unicorn::Utils::Text::utf8::text_iterator &obj) const
		{
			return obj.hash_code();
		}
	};
}

namespace std
{
	template<>
	struct hash<Unicorn::Utils::Text::utf32>
	{
		std::size_t operator()(const Unicorn::Utils::Text::utf32 &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
