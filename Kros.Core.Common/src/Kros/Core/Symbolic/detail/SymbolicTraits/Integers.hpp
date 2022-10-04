#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Integers_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Integers_hpp

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<uint8_t>
	{
		static uint8_t FromData(ObjectDataView data);
		static ObjectData ToData(uint8_t obj);
	};

	template <>
	struct SymbolicTraits<uint16_t>
	{
		static uint16_t FromData(ObjectDataView data);
		static ObjectData ToData(uint16_t obj);
	};

	template <>
	struct SymbolicTraits<uint32_t>
	{
		static uint32_t FromData(ObjectDataView data);
		static ObjectData ToData(uint32_t obj);
	};

	template <>
	struct SymbolicTraits<uint64_t>
	{
		static uint64_t FromData(ObjectDataView data);
		static ObjectData ToData(uint64_t obj);
	};

	template <>
	struct SymbolicTraits<int8_t>
	{
		static int8_t FromData(ObjectDataView data);
		static ObjectData ToData(int8_t obj);
	};

	template <>
	struct SymbolicTraits<int16_t>
	{
		static int16_t FromData(ObjectDataView data);
		static ObjectData ToData(int16_t obj);
	};

	template <>
	struct SymbolicTraits<int32_t>
	{
		static int32_t FromData(ObjectDataView data);
		static ObjectData ToData(int32_t obj);
	};

	template <>
	struct SymbolicTraits<int64_t>
	{
		static int64_t FromData(ObjectDataView data);
		static ObjectData ToData(int64_t obj);
	};
}

#endif
