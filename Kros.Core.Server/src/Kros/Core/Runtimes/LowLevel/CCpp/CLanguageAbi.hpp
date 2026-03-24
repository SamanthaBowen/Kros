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

#ifndef Kros_Core_Runtimes_LowLevel_CCpp_CLanguageAbi_hpp
#define Kros_Core_Runtimes_LowLevel_CCpp_CLanguageAbi_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Runtimes/LowLevel/RuntimeAbi.hpp"

namespace Kros::Core::LowLevel::CCpp
{
	struct SystemVCLanguageAbi
	{
		SystemVAbi RuntimeAbi;
		
		constexpr bool operator ==(const SystemVCLanguageAbi& rhs) const;
		constexpr bool operator !=(const SystemVCLanguageAbi& rhs) const;
		
		size_t hash_code() const;
		
		constexpr bool IsSubsetOf(SystemVCLanguageAbi other) const;
	};
	
	class CLanguageAbi :
		public std::variant<SystemVCLanguageAbi>
	{
		public:
			constexpr CLanguageAbi(std::variant<SystemVCLanguageAbi> other);
			constexpr CLanguageAbi(SystemVCLanguageAbi other);
			constexpr CLanguageAbi(RuntimeAbi underlyingAbi, std::string_view cLanguageAbi);
			
			std::string GetHyphenatedTupleSuffix() const;
			RuntimeAbi GetUnderlyingAbi() const;
			bool IsSubsetOf(CLanguageAbi other) const;
		private:
			static constexpr CLanguageAbi Parse(RuntimeAbi underlyingAbi, std::string_view cLanguageAbi);
	};
	
	inline constexpr bool SystemVCLanguageAbi::operator ==(const SystemVCLanguageAbi& rhs) const
	{
		return RuntimeAbi == rhs.RuntimeAbi;
	}
	
	inline constexpr bool SystemVCLanguageAbi::operator !=(const SystemVCLanguageAbi& rhs) const
	{
		return RuntimeAbi != rhs.RuntimeAbi;
	}
	
	inline size_t SystemVCLanguageAbi::hash_code() const
	{
		return Utils::combined_hash(RuntimeAbi);
	}
	
	inline constexpr bool SystemVCLanguageAbi::IsSubsetOf(SystemVCLanguageAbi other) const
	{
		return RuntimeAbi.IsSubsetOf(other.RuntimeAbi);
	}
	
	inline constexpr CLanguageAbi::CLanguageAbi(std::variant<SystemVCLanguageAbi> other) :
		std::variant<SystemVCLanguageAbi>(std::move(other))
	{
	}
	
	inline constexpr CLanguageAbi::CLanguageAbi(SystemVCLanguageAbi other) :
		std::variant<SystemVCLanguageAbi>(std::move(other))
	{
	}

	inline constexpr CLanguageAbi::CLanguageAbi(RuntimeAbi underlyingAbi, std::string_view cLanguageAbi) :
		CLanguageAbi(Parse(std::move(underlyingAbi), cLanguageAbi))
	{
	}

	inline constexpr CLanguageAbi CLanguageAbi::Parse(RuntimeAbi underlyingAbi, std::string_view cLanguageAbi)
	{
		if (cLanguageAbi == "c_systemv")
			return SystemVCLanguageAbi { std::get<SystemVAbi>(underlyingAbi) };
		else
			throw std::invalid_argument("Unknown C Language ABI.");
	}

	inline std::string CLanguageAbi::GetHyphenatedTupleSuffix() const
	{
		return "-c_systemv";
	}
	
	inline RuntimeAbi CLanguageAbi::GetUnderlyingAbi() const
	{
		return
			std::visit
			(
				[](const auto& obj)
				{
					return obj.RuntimeAbi;
				},
				(const std::variant<SystemVCLanguageAbi>&)(*this)
			);
	}
	
	inline bool CLanguageAbi::IsSubsetOf(CLanguageAbi other) const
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
					(const std::variant<SystemVCLanguageAbi>&)(*this)
				);
		}
		else
			return false;
	}
}

namespace std
{
	template <> struct hash<Kros::Core::LowLevel::CCpp::SystemVCLanguageAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::SystemVCLanguageAbi& obj) const { return obj.hash_code(); }
	};
	
	template <>
	struct hash<Kros::Core::LowLevel::CCpp::CLanguageAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::CCpp::CLanguageAbi& obj) const
		{
			return
				std::hash<std::variant<Kros::Core::LowLevel::CCpp::SystemVCLanguageAbi>>()
				(obj);
		}
	};
}

#endif
