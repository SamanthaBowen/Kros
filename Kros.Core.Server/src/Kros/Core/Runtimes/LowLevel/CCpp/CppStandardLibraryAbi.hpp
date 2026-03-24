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

#ifndef Kros_Core_Runtimes_LowLevel_CCpp_CppStandardLibraryAbi_hpp
#define Kros_Core_Runtimes_LowLevel_CCpp_CppStandardLibraryAbi_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "CppLanguageAbi.hpp"

namespace Kros::Core::LowLevel::CCpp
{
	enum class CppStandardLibraryId
	{
		LlvmLibcpp,
		GnuLibstdcpp,
	};

	inline std::string to_string(CppStandardLibraryId obj)
	{
		switch (obj)
		{
			case CppStandardLibraryId::LlvmLibcpp:
				return "llvm_libc++";
			case CppStandardLibraryId::GnuLibstdcpp:
				return "gnu_libstdc++";
		}

		throw std::logic_error("Invalid enum value.");
	}

	inline CppStandardLibraryId MakeCppStandardLibraryId(std::string_view str)
	{
		if (str == "llvm_libc++")
			return CppStandardLibraryId::LlvmLibcpp;
		else if (str == "gnu_libstdc++")
			return CppStandardLibraryId::GnuLibstdcpp;
		else
			throw std::invalid_argument("Unknown enum value string.");
	}

	struct CppStandardLibraryAbi
	{
		CppLanguageAbi LanguageAbi;
		CppStandardLibraryId StandardLibrary;
		
		constexpr bool operator ==(const CppStandardLibraryAbi& rhs) const;
		constexpr bool operator !=(const CppStandardLibraryAbi& rhs) const;
		
		size_t hash_code() const;
		
		constexpr CppLanguageAbi GetUnderlyingAbi() const;
		bool IsSubsetOf(CppStandardLibraryAbi other) const;
		bool IsSubsetOf(CppLanguageAbi other) const;
	};
	
	inline constexpr bool CppStandardLibraryAbi::operator ==(const CppStandardLibraryAbi& rhs) const
	{
		return
			(LanguageAbi == rhs.LanguageAbi) and
			(StandardLibrary == rhs.StandardLibrary);
	}
	
	inline constexpr bool CppStandardLibraryAbi::operator !=(const CppStandardLibraryAbi& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline size_t CppStandardLibraryAbi::hash_code() const
	{
		return Utils::combined_hash(LanguageAbi, StandardLibrary);
	}
	
	inline constexpr CppLanguageAbi CppStandardLibraryAbi::GetUnderlyingAbi() const
	{
		return LanguageAbi;
	}
	
	inline bool CppStandardLibraryAbi::IsSubsetOf(CppStandardLibraryAbi other) const
	{
		return
			LanguageAbi.IsSubsetOf(other.LanguageAbi) and
			StandardLibrary == other.StandardLibrary;
	}
	
	inline bool CppStandardLibraryAbi::IsSubsetOf(CppLanguageAbi other) const
	{
		return LanguageAbi.IsSubsetOf(other);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::LowLevel::CCpp::CppStandardLibraryAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::CppStandardLibraryAbi& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
