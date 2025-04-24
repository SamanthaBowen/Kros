#ifndef Kros_Core_Symbolic_detail_Serializers_Base_hpp
#define Kros_Core_Symbolic_detail_Serializers_Base_hpp

#include <cstdint>

namespace Kros::Core::detail
{
	struct ObjectDataMeta;

	// Exposition
	/*
	template <typename T>
	struct Serializer
	{
		static size_t Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static T Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, T obj);
	}
	*/

	template <typename T, typename Enabled = void>
	struct Serializer;

	template <typename T>
	struct SerializerEmpty
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
		}

		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return T {};
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, T obj)
		{
		}
	};
}

#endif
