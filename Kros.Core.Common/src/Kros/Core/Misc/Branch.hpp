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

#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<ReleaseStage> :
		GeneratedEnumClassSymbolicTraits
		<
			ReleaseStage,
			SymbolicTypeExportTraits<detail::symbols::ReleaseStage::symbol>,
			SymbolicTypeImportTraits<detail::symbols::ReleaseStage::value>,
			SymbolicEnumSymbolCanonicalFieldTraits,
			SymbolicEnumValueTraits<ReleaseStage::Alpha, detail::symbols::ReleaseStage::Alpha::symbol, true>,
			SymbolicEnumValueTraits<ReleaseStage::Beta, detail::symbols::ReleaseStage::Beta::symbol, true>,
			SymbolicEnumValueTraits<ReleaseStage::ReleaseCandidate, detail::symbols::ReleaseStage::ReleaseCandidate::symbol, true>,
			SymbolicEnumValueTraits<ReleaseStage::Release, detail::symbols::ReleaseStage::Release::symbol, true>
		>
	{
	};

	static_assert
	(
		std::is_convertible_v<DataClass, decltype(SymbolicTraits<ReleaseStage>::GetType())> and
		std::is_convertible_v<Object, decltype(SymbolicTraits<ReleaseStage>::GetCanonicalFieldValue(std::declval<ReleaseStage>(), std::declval<Symbol>()))> and
		std::is_convertible_v<ReleaseStage, decltype(SymbolicTraits<ReleaseStage>::InstanceFromCanonical(std::declval<Symbol>(), std::declval<Object>()))>
	);

	template <>
	struct SymbolicTraits<Branch>
	{
		inline static const std::variant<ReleaseStage, Utils::Text::utf8>& GetObjectCastableValue(const Branch& val)
		{
			return val;
		}

		inline static Branch GetFromObjectCastableValue(std::variant<ReleaseStage, Utils::Text::utf8> val)
		{
			return val;
		}
	};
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
