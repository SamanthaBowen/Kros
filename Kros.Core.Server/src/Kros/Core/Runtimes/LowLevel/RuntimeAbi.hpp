#ifndef Kros_Core_Runtimes_LowLevel_RuntimeAbi_hpp
#define Kros_Core_Runtimes_LowLevel_RuntimeAbi_hpp

#include <variant>

#include "Architecture.hpp"

namespace Kros::Core::LowLevel
{
	struct SystemVAbi
	{
		Architecture Architecture;
		
		constexpr bool operator ==(const SystemVAbi& rhs) const;
		constexpr bool operator !=(const SystemVAbi& rhs) const;
		
		constexpr size_t hash_code() const;
		
		constexpr bool IsSubsetOf(SystemVAbi other) const;
	};
	
	struct SystemVX32Abi
	{
		inline static constexpr const Architecture Architecture = Architecture::X86_64;
		
		constexpr bool operator ==(const SystemVX32Abi& rhs) const;
		constexpr bool operator !=(const SystemVX32Abi& rhs) const;
		
		constexpr size_t hash_code() const;
		
		constexpr bool IsSubsetOf(SystemVX32Abi other) const;
	};
	
	class RuntimeAbi :
		public std::variant<SystemVAbi, SystemVX32Abi>
	{
		public:
			RuntimeAbi(std::variant<SystemVAbi, SystemVX32Abi> other);
			constexpr RuntimeAbi(SystemVAbi other);
			constexpr RuntimeAbi(SystemVX32Abi other);
			
			Architecture GetUnderlyingAbi() const;
			bool IsSubsetOf(RuntimeAbi other) const;
			bool IsSubsetOf(Architecture other) const;
	};
	
	inline Architecture RuntimeAbi::GetUnderlyingAbi() const
	{
		return
			std::visit
			(
				[](const auto& obj)
				{
					return obj.Architecture;
				},
				(const std::variant<SystemVAbi, SystemVX32Abi>&)(*this)
			);
	}
	
	inline constexpr bool SystemVAbi::operator ==(const SystemVAbi& rhs) const
	{
		return Architecture == rhs.Architecture;
	}
	
	inline constexpr bool SystemVAbi::operator !=(const SystemVAbi& rhs) const
	{
		return Architecture != rhs.Architecture;
	}
	
	inline constexpr bool SystemVX32Abi::operator ==(const SystemVX32Abi& rhs) const
	{
		static_assert(Architecture == std::decay_t<decltype(rhs)>::Architecture);
		return true;
	}
	
	inline constexpr bool SystemVX32Abi::operator !=(const SystemVX32Abi& rhs) const
	{
		return false;
	}
	
	inline constexpr size_t SystemVAbi::hash_code() const
	{
		return Utils::combined_hash(Architecture);
	}
	
	inline constexpr size_t SystemVX32Abi::hash_code() const
	{
		return Utils::combined_hash(Architecture);
	}
	
	inline constexpr bool SystemVAbi::IsSubsetOf(SystemVAbi other) const
	{
		return Architecture == other.Architecture;
	}
	
	inline constexpr bool SystemVX32Abi::IsSubsetOf(SystemVX32Abi other) const
	{
		static_assert(Architecture == other.Architecture);
		return true;
	}
	
	inline RuntimeAbi::RuntimeAbi(std::variant<SystemVAbi, SystemVX32Abi> other) :
		std::variant<SystemVAbi, SystemVX32Abi>(std::move(other))
	{
	}
	
	inline constexpr RuntimeAbi::RuntimeAbi(SystemVAbi other) :
		std::variant<SystemVAbi, SystemVX32Abi>(std::move(other))
	{
	}
	
	inline constexpr RuntimeAbi::RuntimeAbi(SystemVX32Abi other) :
		std::variant<SystemVAbi, SystemVX32Abi>(std::move(other))
	{
	}
	
	inline bool RuntimeAbi::IsSubsetOf(RuntimeAbi other) const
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
					(const std::variant<SystemVAbi, SystemVX32Abi>&)(*this)
				);
		}
		else
			return false;
	}
	
	inline bool RuntimeAbi::IsSubsetOf(Architecture other) const
	{
		return GetUnderlyingAbi() == other;
	}
}

namespace std
{
	template <> struct hash<Kros::Core::LowLevel::SystemVAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::SystemVAbi& obj) const { return obj.hash_code(); }
	};
	
	template <> struct hash<Kros::Core::LowLevel::SystemVX32Abi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::SystemVX32Abi& obj) const { return obj.hash_code(); }
	};
	
	template <>
	struct hash<Kros::Core::LowLevel::RuntimeAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::RuntimeAbi& obj) const
		{
			return
				std::hash<std::variant<Kros::Core::LowLevel::SystemVAbi, Kros::Core::LowLevel::SystemVX32Abi>>()
				(obj);
		}
	};
}

#endif
