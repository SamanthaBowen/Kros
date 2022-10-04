#ifndef Kros_Core_Runtimes_LowLevel_CCpp_CStandardLibraryAbi_hpp
#define Kros_Core_Runtimes_LowLevel_CCpp_CStandardLibraryAbi_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "CLanguageAbi.hpp"

namespace Kros::Core::LowLevel::CCpp
{
	enum class CStandardLibraryId
	{
		GnuLibc,
		Musl,
		Bionic,
	};

	struct CStandardLibraryAbi
	{
		CLanguageAbi LanguageAbi;
		CStandardLibraryId StandardLibrary;
		
		constexpr bool operator ==(const CStandardLibraryAbi& rhs) const;
		constexpr bool operator !=(const CStandardLibraryAbi& rhs) const;
		
		size_t hash_code() const;
		
		constexpr CLanguageAbi GetUnderlyingAbi() const;
		bool IsSubsetOf(CStandardLibraryAbi other) const;
		bool IsSubsetOf(CLanguageAbi other) const;
	};
	
	inline constexpr bool CStandardLibraryAbi::operator ==(const CStandardLibraryAbi& rhs) const
	{
		return
			(LanguageAbi == rhs.LanguageAbi) and
			(StandardLibrary == rhs.StandardLibrary);
	}
	
	inline constexpr bool CStandardLibraryAbi::operator !=(const CStandardLibraryAbi& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline size_t CStandardLibraryAbi::hash_code() const
	{
		return Utils::combined_hash(LanguageAbi, StandardLibrary);
	}
	
	inline constexpr CLanguageAbi CStandardLibraryAbi::GetUnderlyingAbi() const
	{
		return LanguageAbi;
	}
	
	inline bool CStandardLibraryAbi::IsSubsetOf(CStandardLibraryAbi other) const
	{
		return
			LanguageAbi.IsSubsetOf(other.LanguageAbi) and
			StandardLibrary == other.StandardLibrary;
	}
	
	inline bool CStandardLibraryAbi::IsSubsetOf(CLanguageAbi other) const
	{
		return LanguageAbi.IsSubsetOf(other);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::LowLevel::CCpp::CStandardLibraryAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::CStandardLibraryAbi& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
