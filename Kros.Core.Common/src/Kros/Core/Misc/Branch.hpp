#ifndef Kros_Core_Branch_hpp
#define Kros_Core_Branch_hpp

#include <variant>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Core
{
	enum class ReleaseStage
	{
		Alpha,
		Beta,
		ReleaseCandidate,
		Release
	};
	
	class Branch :
		public std::variant<ReleaseStage, Utils::Text::utf8>
	{
		public:
			Branch(std::variant<ReleaseStage, Utils::Text::utf8> other);
			constexpr Branch(ReleaseStage other);
			Branch(Utils::Text::utf8 other);
			
			size_t hash_code() const;
	};
	
	inline Branch::Branch(std::variant<ReleaseStage, Utils::Text::utf8> other) :
		std::variant<ReleaseStage, Utils::Text::utf8>(std::move(other))
	{
	}
	
	inline constexpr Branch::Branch(ReleaseStage other) :
		std::variant<ReleaseStage, Utils::Text::utf8>(other)
	{
	}
	
	inline Branch::Branch(Utils::Text::utf8 other) :
		std::variant<ReleaseStage, Utils::Text::utf8>(std::move(other))
	{
	}
	
	inline size_t Branch::hash_code() const
	{
		return std::hash<std::variant<ReleaseStage, Utils::Text::utf8>>()(*this);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Branch>
	{
		inline size_t operator ()(const Kros::Core::Branch& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
