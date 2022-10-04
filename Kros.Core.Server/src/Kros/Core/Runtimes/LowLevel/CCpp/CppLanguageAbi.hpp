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
		
		bool IsSubsetOf(ItaniumCppLanguageAbi other) const;
	};
	
	class CppLanguageAbi :
		public std::variant<ItaniumCppLanguageAbi>
	{
		public:
			CppLanguageAbi(std::variant<ItaniumCppLanguageAbi> other);
			constexpr CppLanguageAbi(ItaniumCppLanguageAbi other);

			CLanguageAbi GetUnderlyingAbi() const;
			bool IsSubsetOf(CLanguageAbi other) const;
			bool IsSubsetOf(CppLanguageAbi other) const;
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
	
	inline bool ItaniumCppLanguageAbi::IsSubsetOf(ItaniumCppLanguageAbi other) const
	{
		return CLanguageAbi.IsSubsetOf(other.CLanguageAbi);
	}
	
	inline CppLanguageAbi::CppLanguageAbi(std::variant<ItaniumCppLanguageAbi> other) :
		std::variant<ItaniumCppLanguageAbi>(std::move(other))
	{
	}

	inline constexpr CppLanguageAbi::CppLanguageAbi(ItaniumCppLanguageAbi other) :
		std::variant<ItaniumCppLanguageAbi>(std::move(other))
	{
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
