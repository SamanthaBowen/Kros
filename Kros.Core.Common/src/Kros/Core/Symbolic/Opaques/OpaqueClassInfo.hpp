#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassInfo_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassInfo_hpp

#include <set>
#include <string>
#include <variant>

namespace Kros::Core
{
	class FiatDataClass;
	class ConceptClass;
	class OpaqueClass;
	class Struct;

	struct OpaqueClassInfo
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const OpaqueClassInfo& rhs)
		{
			return lhs << rhs.to_string();
		}

		using direct_bases = std::tuple<>;
		static FiatDataClass symbolic_type();

		std::set<OpaqueClass> DirectOpaqueBases;
		std::set<ConceptClass> DirectConceptBases;

		OpaqueClassInfo() = default;
		explicit OpaqueClassInfo(std::set<OpaqueClass> directOpaqueBases, std::set<ConceptClass> directConceptBases);
		explicit OpaqueClassInfo(std::set<std::variant<OpaqueClass, ConceptClass>> directBases);
		explicit OpaqueClassInfo(const Struct& other);

		std::set<std::variant<OpaqueClass, ConceptClass>> GetBases() const;

		explicit operator Struct() const;

		std::string to_string() const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/ConceptClass.hpp"
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>

#endif
