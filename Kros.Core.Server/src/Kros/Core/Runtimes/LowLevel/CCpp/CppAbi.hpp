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

#ifndef Kros_Core_Runtimes_LowLevel_CCpp_CppAbi_hpp
#define Kros_Core_Runtimes_LowLevel_CCpp_CppAbi_hpp

#include <optional>

#include "CppLanguageAbi.hpp"
#include "CppStandardLibraryAbi.hpp"

namespace Kros::Core::LowLevel::CCpp
{
	class CppAbi;
	
	CppAbi operator &(const CppAbi& lhs, const CppAbi& rhs);
	
	class CppAbi
	{
		friend CppAbi CCpp::operator &(const CppAbi& lhs, const CppAbi& rhs);
		
		public:
			constexpr CppAbi(CppLanguageAbi languageAbi);
			constexpr CppAbi(CppStandardLibraryAbi standardLibraryAbi);
			
			constexpr bool operator ==(const CppAbi& rhs) const;
			constexpr bool operator !=(const CppAbi& rhs) const;
			
			size_t hash_code() const;
			
			std::string GetHyphenatedTupleSuffix() const;

			constexpr CppLanguageAbi GetLanguageAbi() const;
			constexpr std::optional<CppStandardLibraryAbi> GetStandardLibraryAbi() const;
			
			CLanguageAbi GetUnderlyingAbi() const;
			bool IsSubsetOf(CLanguageAbi other) const;
			bool IsSubsetOf(CppAbi other) const;
		private:
			CppLanguageAbi mLanguage;
			std::optional<CppStandardLibraryAbi> mStandardLibrary;
	};
	
	inline CppAbi operator &(const CppAbi& lhs, const CppAbi& rhs)
	{
		CppAbi result(lhs.mLanguage);
		
		if (lhs.mLanguage != rhs.mLanguage)
			throw std::logic_error("Conflicting C Language ABI");
		if ((lhs.mStandardLibrary and rhs.mStandardLibrary) and (*lhs.mStandardLibrary != *rhs.mStandardLibrary))
			throw std::logic_error("Conflicting C Standard Library ABI");
		
		result.mStandardLibrary = lhs.mStandardLibrary ? lhs.mStandardLibrary : rhs.mStandardLibrary;
		if (result.mStandardLibrary and !result.mStandardLibrary->IsSubsetOf(result.mLanguage))
			throw std::logic_error("Given C Standard Library ABI is not a subset of the given C Language ABI");
		
		return result;
	}
	
	inline constexpr CppAbi::CppAbi(CppLanguageAbi languageAbi) :
		mLanguage(languageAbi)
	{
	}
	
	inline constexpr CppAbi::CppAbi(CppStandardLibraryAbi standardLibraryAbi) :
		mLanguage(standardLibraryAbi.GetUnderlyingAbi()),
		mStandardLibrary(standardLibraryAbi)
	{
	}
	
	inline constexpr bool CppAbi::operator ==(const CppAbi& rhs) const
	{
		return
			(mLanguage == rhs.mLanguage) and
			(mStandardLibrary == rhs.mStandardLibrary);
	}
	
	inline constexpr bool CppAbi::operator !=(const CppAbi& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline size_t CppAbi::hash_code() const
	{
		return Utils::combined_hash(mLanguage, mStandardLibrary);
	}
	
	inline std::string CppAbi::GetHyphenatedTupleSuffix() const
	{
		if (auto standardLibraryAbi = GetStandardLibraryAbi())
			return GetLanguageAbi().GetHyphenatedTupleSuffix() + "-" + to_string(standardLibraryAbi->StandardLibrary);
		else
			return GetLanguageAbi().GetHyphenatedTupleSuffix();
	}

	inline constexpr CppLanguageAbi CppAbi::GetLanguageAbi() const
	{
		return mLanguage;
	}
	
	inline constexpr std::optional<CppStandardLibraryAbi> CppAbi::GetStandardLibraryAbi() const
	{
		return mStandardLibrary;
	}
	
	inline CLanguageAbi CppAbi::GetUnderlyingAbi() const
	{
		return mLanguage.GetUnderlyingAbi();
	}
	
	inline bool CppAbi::IsSubsetOf(CLanguageAbi other) const
	{
		return mLanguage.IsSubsetOf(other);
	}
	
	inline bool CppAbi::IsSubsetOf(CppAbi other) const
	{
		return
			mLanguage.IsSubsetOf(other.mLanguage) and
			other.mStandardLibrary ? (mStandardLibrary ? mStandardLibrary->IsSubsetOf(*other.mStandardLibrary) : false) : true;
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::LowLevel::CCpp::CppAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::CppAbi& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
