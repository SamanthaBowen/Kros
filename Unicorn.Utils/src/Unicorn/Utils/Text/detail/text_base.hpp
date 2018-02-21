#ifndef Unicorn_Utils_Text_detail_text_base_hpp
#define Unicorn_Utils_Text_detail_text_base_hpp

#include <iostream>
#include <utility>

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	namespace detail
	{
		/*!
			\brief A base class of text types with an explicitly specified encoding scheme.

			\param String The underlying string type.
		*/
		template <typename String>
		class text_base
		{
			protected:
				String mData;
			public:
				using size_type = size_t;
				using value_type = typename String::value_type;

				template <typename Stream>
				friend auto operator<<(Stream &stream, const text_base<String> &text) -> decltype(stream << std::declval<String>())
				{
					return stream << text.mData;
				}

				text_base()
				{
				}

				text_base(const text_base &obj) :
					mData(obj.mData)
				{
				}

				text_base(text_base &&obj) :
					mData(std::move(obj.mData))
				{
				}

				template <typename String::size_type N>
				text_base(const typename String::value_type (&data)[N]) :
					mData(data)
				{
				}

				template <typename String::size_type N>
				text_base(const typename String::value_type *data) :
					mData(data)
				{
				}

				text_base(std::initializer_list<typename String::value_type> l) :
					mData(l)
				{
				}

				template <typename Itr>
				text_base(Itr first, Itr last) :
					mData(first, last)
				{
				}

				text_base(const String &data) :
					mData(data)
				{
				}

				text_base(String &&data) :
					mData(std::move(data))
				{
				}

				text_base(const typename String::value_type *s, size_t count) :
					mData(s, count)
				{
				}

				operator const String &() const
				{
					return mData;
				}

				operator String &()
				{
					return mData;
				}

				bool operator ==(const text_base<String> &rhs) const
				{
					return mData == rhs.mData;
				}

				bool operator !=(const text_base<String> &rhs) const
				{
					return mData != rhs.mData;
				}

				bool operator <(const text_base<String> &rhs) const
				{
					return mData < rhs.mData;
				}

				bool operator >(const text_base<String> &rhs) const
				{
					return mData > rhs.mData;
				}

				bool operator <=(const text_base<String> &rhs) const
				{
					return mData <= rhs.mData;
				}

				bool operator >=(const text_base<String> &rhs) const
				{
					return mData >= rhs.mData;
				}

				text_base &operator =(const text_base &rhs) = default;
				text_base &operator =(text_base &&rhs) = default;

				size_t hash_code() const
				{
					return std::hash<String>()(mData);
				}

				void push_back(typename String::value_type c)
				{
					mData.push_back(c);
				}

				void reserve(size_t newCapacity)
				{
					mData.reserve(newCapacity);
				}

				decltype(auto) c_str() const
				{
					return mData.c_str();
				}
		};
	}
}
}
}

#endif
