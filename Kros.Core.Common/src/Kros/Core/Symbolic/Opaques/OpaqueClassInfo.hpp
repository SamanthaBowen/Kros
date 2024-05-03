#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassInfo_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassInfo_hpp

#include <set>
#include <string>

namespace Kros::Core
{
	class FiatDataClass;
	class OpaqueClass;
	class Struct;

	struct OpaqueClassInfo
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const OpaqueClassInfo& rhs)
		{
			return lhs << rhs.to_string();
		}

		static FiatDataClass symbolic_type();

		std::set<OpaqueClass> DirectBases;

		OpaqueClassInfo() = default;
		explicit OpaqueClassInfo(std::set<OpaqueClass> directBases);
		explicit OpaqueClassInfo(const Struct& other);

		explicit operator Struct() const;

		std::string to_string() const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>

#endif
