#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Object_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Object_hpp

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<Object>
	{
		inline static bool Is(ObjectDataView data)
		{
			return true;
		}

		static Object FromData(ObjectDataView data)
		{
			return Object(data);
		}

		static ObjectData ToData(const Object& obj)
		{
			return obj.mData;
		}
	};
}

#endif
