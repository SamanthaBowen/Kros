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
			CLanguageAbi(std::variant<SystemVCLanguageAbi> other);
			constexpr CLanguageAbi(SystemVCLanguageAbi other);
			
			RuntimeAbi GetUnderlyingAbi() const;
			bool IsSubsetOf(CLanguageAbi other) const;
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
	
	inline CLanguageAbi::CLanguageAbi(std::variant<SystemVCLanguageAbi> other) :
		std::variant<SystemVCLanguageAbi>(std::move(other))
	{
	}
	
	inline constexpr CLanguageAbi::CLanguageAbi(SystemVCLanguageAbi other) :
		std::variant<SystemVCLanguageAbi>(std::move(other))
	{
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
