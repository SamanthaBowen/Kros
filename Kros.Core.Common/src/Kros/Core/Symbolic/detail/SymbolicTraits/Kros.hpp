#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Kros_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Kros_hpp

#include "GeneratedDataClass.hpp"

#include "Kros/Utils/Resources/uri.hpp"
#include "Kros/Core/Symbolic/Standard/Resources.hpp"
#include "Kros/Core/detail/symbols.hpp"

namespace Kros::Core
{
	namespace detail
	{
		inline Utils::Text::utf8 GetUriAscii(const Utils::uri& val)
		{
			return val.ascii();
		}
	}

	template <>
	struct SymbolicTraits<Utils::uri> :
		GeneratedDataClassSymbolicTraits
		<
			Utils::uri,
			SymbolicTypeExportTraits<Standard::Uri::symbol>,
			SymbolicTypeImportTraits<Standard::Uri::value>,
			SymbolicCanonicalFieldTraits<&Standard::Uri::AsciiUri::symbol, &detail::GetUriAscii>
		>
	{
	};

	struct Id;

	template <>
	struct SymbolicTraits<Id> :
		GeneratedDataClassSymbolicTraits
		<
			Id,
			SymbolicTypeExportTraits<detail::symbols::Id::symbol>,
			SymbolicTypeImportTraits<detail::symbols::Id::value>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::Id::Uuid::symbol, &Id::Uuid>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::Id::ReverseDomainName::symbol, &Id::ReverseDomainName>
		>
	{
	};
}

#endif
