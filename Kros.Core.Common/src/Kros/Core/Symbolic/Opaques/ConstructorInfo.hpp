#ifndef Kros_Core_Symbolic_Opaques_ConstructorInfo_hpp
#define Kros_Core_Symbolic_Opaques_ConstructorInfo_hpp

#include <string>

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct ConstructorInfo
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const ConstructorInfo& rhs)
		{
			return lhs << rhs.to_string();
		}

		using direct_bases = std::tuple<>;
		static FiatDataClass symbolic_type();

		bool IsBase;
		bool IsConcrete;

		ConstructorInfo(bool isBase, bool isConcrete);
		explicit ConstructorInfo(const Struct& other);

		explicit operator Struct() const;

		std::string to_string() const;
	};

	inline ConstructorInfo::ConstructorInfo(bool isBase, bool isConcrete) :
		IsBase(isBase),
		IsConcrete(isConcrete)
	{
	}
};

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
