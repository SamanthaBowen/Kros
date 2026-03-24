/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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

	inline std::string to_string(CStandardLibraryId obj)
	{
		switch (obj)
		{
			case CStandardLibraryId::GnuLibc:
				return "gnu";
			case CStandardLibraryId::Musl:
				return "musl";
			case CStandardLibraryId::Bionic:
				return "bionic";
		}

		throw std::logic_error("Invalid enum value.");
	}

	inline CStandardLibraryId MakeCStandardLibraryId(std::string_view str)
	{
		if (str == "gnu")
			return CStandardLibraryId::GnuLibc;
		else if (str == "musl")
			return CStandardLibraryId::Musl;
		else if (str == "bionic")
			return CStandardLibraryId::Bionic;
		else
			throw std::invalid_argument("Unknown enum value string.");
	}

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
