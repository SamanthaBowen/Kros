#ifndef Kros_Core_Symbolic_detail_Serializers_Structures_hpp
#define Kros_Core_Symbolic_detail_Serializers_Structures_hpp

#include <type_traits>
#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

#include "Kros/Core/Symbolic/Struct.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<Struct>
	{
		static Struct Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Struct& obj);
	};

	template <typename T>
	struct Serializer
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<Struct, T> and std::is_convertible_v<T, Struct>
		>
	>
	{
		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			return static_cast<T>(Serializer<Struct>::Read(data, extra));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const T &obj)
		{
			Serializer<Struct>::Write(data, extra, static_cast<Struct>(obj));
		}
	};
}

#endif
