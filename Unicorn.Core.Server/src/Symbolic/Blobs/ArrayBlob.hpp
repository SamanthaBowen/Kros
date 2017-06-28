#ifndef Unicorn_Core_Symbolic_Blobs_ArrayBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_ArrayBlob_hpp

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
	namespace detail
	{
		template <typename ElementBlob, size_t Length, typename T>
		struct ArrayReader
		{
			T operator()(char *&data)
			{
				T list;
				list.reserve(Length);

				for (size_t i = 0; i < Length; ++i)
					list.push_back(ElementBlob().template Read<typename T::value_type>(data));

				return list;
			}
		};

		template <typename ElementBlob, size_t Length, typename Element>
		struct ArrayReader<ElementBlob, Length, std::array<Element, Length>>
		{
			std::array<Element, Length> operator()(char *&data)
			{
				std::array<Element, Length> array;

				for (size_t i = 0; i < Length; ++i)
					array[i] = ElementBlob().template Read<Element>(data);

				return array;
			}
		};
	}

	template <typename ElementBlob, size_t Length>
	class ArrayBlob
	{
		public:
			template <typename U>
			U Read(char *&data)
			{
				return detail::ArrayReader<ElementBlob, Length, U>()(data);
			}

			template <typename Object>
			constexpr size_t GetWriteSize(const Object &obj)
			{
				size_t size = 0;

				for (size_t i = 0; i < Length; ++i)
					size += ElementBlob().GetWriteSize(obj[i]);

				return size;
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				for (size_t i = 0; i < Length; ++i)
					ElementBlob().Write(obj[i], out);
			}
	};
}
}
}
}

#endif
