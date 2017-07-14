#ifndef Unicorn_Utils_Text_detail_text_base_hpp
#define Unicorn_Utils_Text_detail_text_base_hpp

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

				template <typename Stream>
				friend Stream &&operator<<(Stream &&stream, const text_base<String> &text)
				{
					return stream << text.mData;
				}

				text_base()
				{
				}

				template <typename String::size_type N>
				text_base(const typename String::value_type (&data)[N]) :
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

				operator const String &() const
				{
					return mData;
				}

				operator String &()
				{
					return mData;
				}

				bool operator ==(const text_base<String> &rhs)
				{
					return mData == rhs.mData;
				}

				bool operator !=(const text_base<String> &rhs)
				{
					return mData != rhs.mData;
				}
		};
	}
}
}
}

#endif
