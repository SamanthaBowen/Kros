#ifndef Unicorn_Utils_Text_text_base_hpp
#define Unicorn_Utils_Text_text_base_hpp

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
				template <typename Stream>
				friend Stream &&operator<<(Stream &&stream, const text_base<String> &text)
				{
					return stream << text.mData;
				}

				text_base()
				{
				}

				template <size_t N>
				text_base(const typename String::value_type (&data)[N]) :
					mData(data)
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
