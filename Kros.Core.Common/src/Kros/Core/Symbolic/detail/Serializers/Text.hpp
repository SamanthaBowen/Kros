#ifndef Kros_Core_Symbolic_detail_Serializers_Text_hpp
#define Kros_Core_Symbolic_detail_Serializers_Text_hpp

#include <string>
#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"
#include "Integers.hpp"

namespace Kros::Core::detail
{
	template <typename Char, typename Int>
	struct SerializerCharacter
	{
		inline static void Skip(Utils::array_view<uint8_t>& data)
		{
			return Serializer<Int>::Skip(data);
		}

		inline static Char Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			return Char(Serializer<Int>::Read(data, extra));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, Char obj)
		{
			Serializer<Int>::Write(data, extra, Int(obj));
		}
	};

	// TODO: char8_t

	template <>
	struct Serializer<char> :
		SerializerCharacter<char, uint8_t>
	{
	};

	template <>
	struct Serializer<char16_t> :
		SerializerCharacter<char16_t, uint16_t>
	{
	};

	template <>
	struct Serializer<char32_t> :
		SerializerCharacter<char32_t, uint32_t>
	{
	};

	template <typename T>
	struct Serializer<std::basic_string<T>>
	{
		inline static std::basic_string<T> Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			std::basic_string<T> result;

			const auto count = Serializer<uint64_t>::Read(data, extra);

			for (size_t i = 0; i < count; ++i)
				result.push_back(Serializer<T>::Read(data, extra));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const std::basic_string<T>& obj)
		{
			Serializer<uint64_t>::Write(data, extra, obj.size());

			for (const auto item : obj)
				Serializer<T>::Write(data, extra, item);
		}
	};
}

#endif
