#ifndef Unicorn_Core_Symbolic_Blobs_ListBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_ListBlob_hpp

#include <array>
#include <cstring>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	template <typename CountBlob, typename ElementBlob>
	class ListBlob
	{
		private:
			ElementBlob mElementBlob;
		public:
			ListBlob(ElementBlob elementBlob = ElementBlob()) :
				mElementBlob(elementBlob)
			{
			}

			template <typename U>
			auto Read(const char *&data) const
				-> decltype( std::declval<typename U::size_type>(), U() )
			{
				typename U::size_type count = CountBlob().template Read<typename U::size_type>(data);

				U list;
				list.reserve(count);

				for (size_t i = 0; i < count; ++i)
					list.push_back(mElementBlob.template Read<typename U::value_type>(data));

				return list;
			}

			template <typename Object>
			constexpr auto GetWriteSize(const Object &obj) const
				-> decltype( std::declval<Object>().size(), size_t() )
			{
				auto count = obj.size();
				size_t size = CountBlob().GetWriteSize(count);

				for (size_t i = 0; i < count; ++i)
					size += mElementBlob.GetWriteSize(obj[i]);

				return size;
			}

			template <typename Object, typename Out>
			auto Write(const Object &obj, Out &out) const
				-> decltype( std::declval<Object>().size(), std::declval<Object>()[size_t()], std::declval<void>() )
			{
				auto count = obj.size();
				CountBlob().Write(count, out);

				for (size_t i = 0; i < count; ++i)
					mElementBlob.Write(obj[i], out);
			}
	};
}
}
}
}

#endif
