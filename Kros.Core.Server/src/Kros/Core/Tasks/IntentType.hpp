#ifndef Kros_Core_Tasks_IntentType_hpp
#define Kros_Core_Tasks_IntentType_hpp

#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

#include "Kros/Core/detail/symbols.hpp"

#include "IntentClass.hpp"

namespace Kros::Core
{
	struct IntentType
	{
		IntentClass Class;
	};

	template <>
	struct SymbolicTraits<IntentType> :
		GeneratedDataClassSymbolicTraits
		<
			IntentType,
			SymbolicTypeExportTraits<detail::symbols::IntentType::symbol>,
			SymbolicTypeImportTraits<detail::symbols::IntentType::value>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::IntentType::Class::symbol, &IntentType::Class>
		>
	{
	};
};

#endif
