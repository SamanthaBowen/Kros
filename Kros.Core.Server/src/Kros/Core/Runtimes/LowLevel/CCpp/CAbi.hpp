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

#ifndef Kros_Core_Runtimes_LowLevel_CCpp_CAbi_hpp
#define Kros_Core_Runtimes_LowLevel_CCpp_CAbi_hpp

#include <optional>
#include <Kros/Utils/Hash/hash.hpp>

#include "CLanguageAbi.hpp"
#include "CStandardLibraryAbi.hpp"

namespace Kros::Core::LowLevel::CCpp
{
	class CAbi;
	
	CAbi operator &(const CAbi& lhs, const CAbi& rhs);
	
	class CAbi
	{
		friend CAbi CCpp::operator &(const CAbi& lhs, const CAbi& rhs);
		
		public:
			constexpr CAbi(CLanguageAbi languageAbi);
			constexpr CAbi(CStandardLibraryAbi standardLibraryAbi);
			
			constexpr bool operator ==(const CAbi& rhs) const;
			constexpr bool operator !=(const CAbi& rhs) const;
			
			size_t hash_code() const;
			
			std::string GetHyphenatedTupleSuffix() const;
			constexpr RuntimeAbi GetUnderlyingAbi() const;
			constexpr bool IsSubsetOf(RuntimeAbi other) const;
			constexpr bool IsSubsetOf(CAbi other) const;
			
			constexpr CLanguageAbi GetLanguageAbi() const;
			constexpr std::optional<CStandardLibraryAbi> GetStandardLibraryAbi() const;
		private:
			CLanguageAbi mLanguage;
			std::optional<CStandardLibraryAbi> mStandardLibrary;
	};
	
	inline CAbi operator &(const CAbi& lhs, const CAbi& rhs)
	{
		CAbi result(lhs.mLanguage);
		
		if (lhs.mLanguage != rhs.mLanguage)
			throw std::logic_error("Conflicting C Language ABI");
		if ((lhs.mStandardLibrary and rhs.mStandardLibrary) and (*lhs.mStandardLibrary != *rhs.mStandardLibrary))
			throw std::logic_error("Conflicting C Standard Library ABI");
		
		result.mStandardLibrary = lhs.mStandardLibrary ? lhs.mStandardLibrary : rhs.mStandardLibrary;
		if (result.mStandardLibrary and !result.mStandardLibrary->IsSubsetOf(result.mLanguage))
			throw std::logic_error("Given C Standard Library ABI is not a subset of the given C Language ABI");
		
		return result;
	}
	
	inline constexpr CAbi::CAbi(CLanguageAbi languageAbi) :
		mLanguage(languageAbi),
		mStandardLibrary(std::nullopt)
	{
	}
	
	inline constexpr CAbi::CAbi(CStandardLibraryAbi standardLibraryAbi) :
		mLanguage(standardLibraryAbi.GetUnderlyingAbi()),
		mStandardLibrary(standardLibraryAbi)
	{
	}
	
	inline constexpr bool CAbi::operator ==(const CAbi& rhs) const
	{
		return
			(mLanguage == rhs.mLanguage) and
			(mStandardLibrary == rhs.mStandardLibrary);
	}
	
	inline constexpr bool CAbi::operator !=(const CAbi& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline size_t CAbi::hash_code() const
	{
		return Utils::combined_hash(mLanguage, mStandardLibrary);
	}

	inline std::string CAbi::GetHyphenatedTupleSuffix() const
	{
		if (auto standardLibraryAbi = GetStandardLibraryAbi())
			return GetLanguageAbi().GetHyphenatedTupleSuffix() + "-" + to_string(standardLibraryAbi->StandardLibrary);
		else
			return GetLanguageAbi().GetHyphenatedTupleSuffix() + "-*";
	}
	
	inline constexpr CLanguageAbi CAbi::GetLanguageAbi() const
	{
		return mLanguage;
	}
	
	inline constexpr bool CAbi::IsSubsetOf(RuntimeAbi other) const
	{
		return GetUnderlyingAbi().IsSubsetOf(other);
	}
	
	inline constexpr bool CAbi::IsSubsetOf(CAbi other) const
	{
		return
			mLanguage.IsSubsetOf(other.mLanguage) and
			other.mStandardLibrary ? (mStandardLibrary ? mStandardLibrary->IsSubsetOf(*other.mStandardLibrary) : false) : true;
	}
	
	inline constexpr std::optional<CStandardLibraryAbi> CAbi::GetStandardLibraryAbi() const
	{
		return mStandardLibrary;
	}
	
	inline constexpr RuntimeAbi CAbi::GetUnderlyingAbi() const
	{
		return mLanguage.GetUnderlyingAbi();
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::LowLevel::CCpp::CAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::CAbi& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
