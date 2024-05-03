#ifndef Kros_Core_Symbolic_Opaques_OpaqueConstructorFuncData_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueConstructorFuncData_hpp

#include <string>

#include "Kros/Core/Symbolic/Function.hpp"
#include "ConstructorInfo.hpp"

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct OpaqueConstructorFuncData
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const OpaqueConstructorFuncData& rhs)
		{
			return lhs << rhs.to_string();
		}

		static FiatDataClass symbolic_type();

		ConstructorInfo Info;
		Function Implementation;

		OpaqueConstructorFuncData(ConstructorInfo info, Function implementation);
		explicit OpaqueConstructorFuncData(const Struct& other);

		explicit operator Struct() const;

		std::string to_string() const;
	};

	inline OpaqueConstructorFuncData::OpaqueConstructorFuncData(ConstructorInfo info, Function implementation) :
		Info(std::move(info)),
		Implementation(std::move(implementation))
	{
	}
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
