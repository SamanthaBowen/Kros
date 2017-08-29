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
			U Read(const char *&data)
			{
				typename U::size_type count = CountBlob().template Read<typename U::size_type>(data);

				U list;
				list.reserve(count);

				for (size_t i = 0; i < count; ++i)
					list.push_back(mElementBlob.template Read<typename U::value_type>(data));

				return list;
			}

			template <typename Object>
			constexpr size_t GetWriteSize(const Object &obj)
			{
				auto count = obj.size();
				size_t size = CountBlob().GetWriteSize(count);

				for (size_t i = 0; i < count; ++i)
					size += mElementBlob.GetWriteSize(obj[i]);

				return size;
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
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
