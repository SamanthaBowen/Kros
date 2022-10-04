#ifndef Kros_Core_Symbolic_detail_Serializers_Basic_hpp
#define Kros_Core_Symbolic_detail_Serializers_Basic_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<bool>
	{
		static bool Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, bool obj);
	};

	template <typename T>
	struct Serializer<T, std::enable_if_t<std::is_enum_v<T>>>
	{
		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			return T(Serializer<std::underlying_type_t<T>>::Read(data, extra));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const T& obj)
		{
			Serializer<std::underlying_type_t<T>>::Write(data, extra, std::underlying_type_t<T>(obj));
		}
	};
}

#endif
