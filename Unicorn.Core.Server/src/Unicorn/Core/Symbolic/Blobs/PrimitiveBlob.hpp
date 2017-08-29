#ifndef Unicorn_Core_Symbolic_Blobs_PrimitiveBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_PrimitiveBlob_hpp

#include <cstring>
#include <type_traits>
#include <vector>

#include <boost/endian/conversion.hpp>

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
		template <bool Condition, boost::endian::order Value>
		struct enable_value_if
		{
		};

		template <boost::endian::order Value>
		struct enable_value_if<true, Value>
		{
			static constexpr decltype(Value) value = Value;
		};

		template <bool Condition, boost::endian::order Value>
		constexpr boost::endian::order enable_value_if_v = enable_value_if<Condition, Value>::value;
	}

	template <typename T, boost::endian::order EncodedOrder = detail::enable_value_if_v<sizeof(T) <= 1, boost::endian::order::native>, typename Enabled = void>
	class PrimitiveBlob
	{
		public:
			template <typename U>
			U Read(char *&data) const
			{
				T val;

				std::memcpy(&val, data, sizeof(T));
				data = data + sizeof(T);

				val = boost::endian::conditional_reverse<EncodedOrder, boost::endian::order::native>(val);
				return val;
			}

			constexpr size_t GetWriteSize(T val) const
			{
				return sizeof(T);
			}

			void Write(T obj, std::vector<char> &out) const
			{
				size_t index = out.size();

				out.resize(index + sizeof(T));

				obj = boost::endian::conditional_reverse<boost::endian::order::native, EncodedOrder>(obj);
				std::memcpy(out.data() + index, &obj, sizeof(T));
			}
	};

	template <typename T, typename Enabled>
	class PrimitiveBlob<T, boost::endian::order::native, Enabled>
	{
		public:
			constexpr PrimitiveBlob() = default;

			template <typename U>
			U Read(const char *&data) const
			{
				T val;

				std::memcpy(&val, data, sizeof(T));
				data = data + sizeof(T);

				return val;
			}

			constexpr size_t GetWriteSize() const
			{
				return sizeof(T);
			}

			constexpr size_t GetWriteSize(T val) const
			{
				return sizeof(T);
			}

			void Write(T obj, std::vector<char> &out) const
			{
				size_t index = out.size();

				out.resize(index + sizeof(T));

				std::memcpy(out.data() + index, &obj, sizeof(T));
			}
	};

	template <typename T, boost::endian::order EncodedOrder>
	class PrimitiveBlob
	<
		T, EncodedOrder,
		typename std::enable_if
		<
			std::is_same<T, char>::value &&
			!std::is_same<T, int8_t>::value
		>::type
	> :
		public PrimitiveBlob<int8_t, EncodedOrder>
	{
	};

	template <typename T>
	class PrimitiveBlob
	<
		T, boost::endian::order::native,
		typename std::enable_if
		<
			std::is_same<T, char>::value &&
			!std::is_same<T, int8_t>::value
		>::type
	> :
		public PrimitiveBlob<int8_t, boost::endian::order::native>
	{
	};

	template <typename T, boost::endian::order EncodedOrder>
	class PrimitiveBlob
	<
		T, EncodedOrder,
		typename std::enable_if
		<
			std::is_same<T, unsigned char>::value &&
			!std::is_same<T, uint8_t>::value
		>::type
	> :
		public PrimitiveBlob<uint8_t, EncodedOrder>
	{
	};

	template <typename T>
	class PrimitiveBlob
	<
		T, boost::endian::order::native,
		typename std::enable_if
		<
			std::is_same<T, unsigned char>::value &&
			!std::is_same<T, uint8_t>::value
		>::type
	> :
		public PrimitiveBlob<uint8_t, boost::endian::order::native>
	{
	};

	template <boost::endian::order EncodedOrder, typename Enable>
	class PrimitiveBlob<bool, EncodedOrder, Enable> :
		public PrimitiveBlob<bool, boost::endian::order::native, Enable>
	{
	};

	template <typename Enable>
	class PrimitiveBlob<bool, boost::endian::order::native, Enable>
	{
		public:
			constexpr PrimitiveBlob() = default;

			template <typename U>
			U Read(const char *&data) const
			{
				return bool((data++)[0]);
			}

			constexpr size_t GetWriteSize(bool val) const
			{
				return 1;
			}

			void Write(bool obj, std::vector<char> &out) const
			{
				out.push_back(obj ? 0xff : 0x00);
			}
	};
}
}
}
}

#endif
