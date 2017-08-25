#ifndef Unicorn_Core_Symbolic_Blobs_RuntimeLengthArrayBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RuntimeLengthArrayBlob_hpp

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
		template <typename ElementBlob, typename T>
		struct RuntimeLengthArrayReader
		{
			const ElementBlob ElementBlobV;
			const size_t Length;

			constexpr RuntimeLengthArrayReader(ElementBlob elementBlob, size_t length) :
				ElementBlobV(elementBlob),
				Length(length)
			{
			}

			T operator()(char *&data)
			{
				T list;
				list.reserve(Length);

				for (size_t i = 0; i < Length; ++i)
					list.push_back(ElementBlobV.template Read<typename T::value_type>(data));

				return list;
			}
		};

		template <typename ElementBlob, size_t ArrayLength, typename Element>
		struct RuntimeLengthArrayReader<ElementBlob, std::array<Element, ArrayLength>>
		{
			const ElementBlob ElementBlobV;
			const size_t Length;

			constexpr RuntimeLengthArrayReader(ElementBlob elementBlob, size_t length) :
				ElementBlobV(elementBlob),
				Length(length)
			{
				if (Length != ArrayLength)
					throw std::out_of_range("Length of desired array does not match what is received.");
			}

			std::array<Element, ArrayLength> operator()(char *&data)
			{
				std::array<Element, ArrayLength> array;

				for (size_t i = 0; i < ArrayLength; ++i)
					array[i] = ElementBlobV.template Read<Element>(data);

				return array;
			}
		};
	}

	template <typename ElementBlob>
	class RuntimeLengthArrayBlob
	{
		private:
			ElementBlob mElementBlob;
			size_t mLength;
		public:
			RuntimeLengthArrayBlob(ElementBlob elementBlob, size_t length) :
				mElementBlob(elementBlob),
				mLength(length)
			{
			}

			template <typename U>
			U Read(char *&data)
			{
				return detail::RuntimeLengthArrayReader<ElementBlob, U>(mElementBlob, mLength)(data);
			}

			template <typename Object>
			size_t GetWriteSize(const Object &obj)
			{
				size_t size = 0;

				for (size_t i = 0; i < mLength; ++i)
					size += mElementBlob.GetWriteSize(obj[i]);

				return size;
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				for (size_t i = 0; i < mLength; ++i)
					mElementBlob.Write(obj[i], out);
			}
	};
}
}
}
}

#endif
