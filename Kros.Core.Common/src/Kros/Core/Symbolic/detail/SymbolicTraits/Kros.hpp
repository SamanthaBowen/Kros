#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Kros_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Kros_hpp

#include "GeneratedDataClass.hpp"

#include "Kros/Utils/Resources/uri.hpp"
#include "Kros/Core/Symbolic/Standard/Resources.hpp"
#include "Kros/Core/detail/symbols.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Utils::uri> :
		GeneratedDataClassSymbolicTraits
		<
			Utils::uri,
			SymbolicTypeExportTraits<Standard::Uri::symbol>,
			SymbolicTypeImportTraits<Standard::Uri::value>,
			SymbolicCanonicalFieldTraits<[]() { return Subsymbol(Standard::Uri::AsciiUri::symbol()); }, [] (const Utils::uri& val) { return Utils::Text::utf8(val.ascii()); }>
		>
	{
	};

	struct Id;

	template <>
	struct SymbolicTraits<Id> :
		GeneratedDataClassSymbolicTraits
		<
			Id,
			SymbolicTypeImportTraits<detail::symbols::Id::value>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(detail::symbols::Id::symbol(), "Uuid"); }, &Id::Uuid>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(detail::symbols::Id::symbol(), "ReverseDomainName"); }, &Id::ReverseDomainName>
		>
	{
	};
}

#endif
