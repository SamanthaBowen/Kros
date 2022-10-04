#ifndef Kros_Core_Symbolic_detail_Serializers_Integers_hpp
#define Kros_Core_Symbolic_detail_Serializers_Integers_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<uint8_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data);
		static uint8_t Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, uint8_t obj);
	};

	template <>
	struct Serializer<uint16_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data);
		static uint16_t Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, uint16_t obj);
	};

	template <>
	struct Serializer<uint32_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data);
		static uint32_t Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, uint32_t obj);
	};

	template <>
	struct Serializer<uint64_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data);
		static uint64_t Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, uint64_t obj);
	};

	template <typename T, typename Unsigned>
	struct SerializerSigned
	{
		inline static void Skip(Utils::array_view<uint8_t>& data)
		{
			return Serializer<Unsigned>::Skip(data);
		}

		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			// C++20 seems to require that casting be implemented using two's complement.
			return T(Serializer<Unsigned>::Read(data, extra));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, T obj)
		{
			// C++20 seems to require that casting be implemented using two's complement.
			Serializer<Unsigned>::Write(data, extra, Unsigned(obj));
		}
	};

	template <> struct Serializer<int8_t> : SerializerSigned<int8_t, uint8_t> {};
	template <> struct Serializer<int16_t> : SerializerSigned<int16_t, uint16_t> {};
	template <> struct Serializer<int32_t> : SerializerSigned<int32_t, uint32_t> {};
	template <> struct Serializer<int64_t> : SerializerSigned<int64_t, uint64_t> {};
}

#endif
