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

#ifndef Kros_Core_Runtimes_LowLevel_CCpp_CppLanguageAbi_hpp
#define Kros_Core_Runtimes_LowLevel_CCpp_CppLanguageAbi_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "CLanguageAbi.hpp"

namespace Kros::Core::LowLevel::CCpp
{
	struct ItaniumCppLanguageAbi
	{
		CLanguageAbi CLanguageAbi;
		
		constexpr bool operator ==(const ItaniumCppLanguageAbi& rhs) const;
		constexpr bool operator !=(const ItaniumCppLanguageAbi& rhs) const;
		
		size_t hash_code() const;
		
		std::string GetHyphenatedTupleSuffix() const;
		bool IsSubsetOf(ItaniumCppLanguageAbi other) const;
	};
	
	class CppLanguageAbi :
		public std::variant<ItaniumCppLanguageAbi>
	{
		public:
			constexpr CppLanguageAbi(std::variant<ItaniumCppLanguageAbi> other);
			constexpr CppLanguageAbi(ItaniumCppLanguageAbi other);
			constexpr CppLanguageAbi(CLanguageAbi underlyingAbi, std::string_view cppLanguageAbi);

			std::string GetHyphenatedTupleSuffix() const;
			CLanguageAbi GetUnderlyingAbi() const;
			bool IsSubsetOf(CLanguageAbi other) const;
			bool IsSubsetOf(CppLanguageAbi other) const;
		private:
			static constexpr CppLanguageAbi Parse(CLanguageAbi underlyingAbi, std::string_view cppLanguageAbi);
	};
	
	inline constexpr bool ItaniumCppLanguageAbi::operator ==(const ItaniumCppLanguageAbi& rhs) const
	{
		return CLanguageAbi == rhs.CLanguageAbi;
	}
	
	inline constexpr bool ItaniumCppLanguageAbi::operator !=(const ItaniumCppLanguageAbi& rhs) const
	{
		return CLanguageAbi != rhs.CLanguageAbi;
	}
	
	inline size_t ItaniumCppLanguageAbi::hash_code() const
	{
		return Utils::combined_hash(CLanguageAbi);
	}
	
	inline std::string ItaniumCppLanguageAbi::GetHyphenatedTupleSuffix() const
	{
		return "-cpp_itanium";
	}

	inline bool ItaniumCppLanguageAbi::IsSubsetOf(ItaniumCppLanguageAbi other) const
	{
		return CLanguageAbi.IsSubsetOf(other.CLanguageAbi);
	}
	
	inline constexpr CppLanguageAbi::CppLanguageAbi(std::variant<ItaniumCppLanguageAbi> other) :
		std::variant<ItaniumCppLanguageAbi>(std::move(other))
	{
	}

	inline constexpr CppLanguageAbi::CppLanguageAbi(ItaniumCppLanguageAbi other) :
		std::variant<ItaniumCppLanguageAbi>(std::move(other))
	{
	}

	inline constexpr CppLanguageAbi::CppLanguageAbi(CLanguageAbi underlyingAbi, std::string_view cppLanguageAbi) :
		CppLanguageAbi(Parse(std::move(underlyingAbi), cppLanguageAbi))
	{
	}

	inline constexpr CppLanguageAbi CppLanguageAbi::Parse(CLanguageAbi underlyingAbi, std::string_view cppLanguageAbi)
	{
		if (cppLanguageAbi == "cpp_itanium")
			return ItaniumCppLanguageAbi { std::move(underlyingAbi) };
		else
			throw std::invalid_argument("Unknown C++ Language ABI.");
	}

	inline std::string CppLanguageAbi::GetHyphenatedTupleSuffix() const
	{
		return std::visit([](auto obj) { return obj.GetHyphenatedTupleSuffix(); }, (const std::variant<ItaniumCppLanguageAbi>&)(*this));
	}

	inline CLanguageAbi CppLanguageAbi::GetUnderlyingAbi() const
	{
		return
			std::visit
			(
				[](const auto& obj)
				{
					return obj.CLanguageAbi;
				},
				(const std::variant<ItaniumCppLanguageAbi>&)(*this)
			);
	}
	
	inline bool CppLanguageAbi::IsSubsetOf(CLanguageAbi other) const
	{
		return GetUnderlyingAbi().IsSubsetOf(other);
	}
	
	inline bool CppLanguageAbi::IsSubsetOf(CppLanguageAbi other) const
	{
		if (index() == other.index())
		{
			return
				std::visit
				(
					[&other](const auto& obj)
					{
						using T = std::decay_t<decltype(obj)>;
						
						return obj.IsSubsetOf(std::get<T>(other));
					},
					(const std::variant<ItaniumCppLanguageAbi>&)(*this)
				);
		}
		else
			return false;
	}
}

namespace std
{
	template <> struct hash<Kros::Core::LowLevel::CCpp::ItaniumCppLanguageAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::ItaniumCppLanguageAbi& obj) const { return obj.hash_code(); }
	};
	
	template <>
	struct hash<Kros::Core::LowLevel::CCpp::CppLanguageAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::CppLanguageAbi& obj) const
		{
			return
				std::hash<std::variant<Kros::Core::LowLevel::CCpp::ItaniumCppLanguageAbi>>()
				(obj);
		}
	};
}

#endif
