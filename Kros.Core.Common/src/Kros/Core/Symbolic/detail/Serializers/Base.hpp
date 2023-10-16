#ifndef Kros_Core_Symbolic_detail_Serializers_Base_hpp
#define Kros_Core_Symbolic_detail_Serializers_Base_hpp

#include <cstdint>

namespace Kros::Core::detail
{
	struct ObjectDataExtra;

	template <typename T, typename Enabled = void>
	struct Serializer;

	template <typename T>
	struct SerializerVoid
	{
		inline static void Skip(Utils::array_view<uint8_t>& data)
		{
		}

		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			return T {};
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, T obj)
		{
		}
	};
}

#endif
