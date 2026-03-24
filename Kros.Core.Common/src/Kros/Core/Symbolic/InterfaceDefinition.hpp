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

#ifndef Kros_Core_Symbolic_InterfaceDefinition_hpp
#define Kros_Core_Symbolic_InterfaceDefinition_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Interface.hpp"
#include "Lambda.hpp"

namespace Kros::Core
{
	struct SymbolDefinition
	{
		Symbol Symbol;
		std::optional<Lambda> FieldDefinition;

		bool operator ==(const SymbolDefinition& rhs) const;
		bool operator !=(const SymbolDefinition& rhs) const;

		size_t hash_code() const;
	};

	class InterfaceDefinition
	{
		public:
			InterfaceDefinition(Interface interface);

			bool operator ==(const InterfaceDefinition& rhs) const;
			bool operator !=(const InterfaceDefinition& rhs) const;

			size_t hash_code() const;

			const Interface& GetInterface() const;
			const std::unordered_map<Symbol, SymbolDefinition>& GetSymbolDefinitionsBySymbol() const;
			SymbolDefinition GetSymbolDefinition(const Symbol& symbol) const;
			void AddSymbolDefinition(SymbolDefinition symbolDefinition);
		private:
			Interface mInterface;
			std::unordered_map<Symbol, SymbolDefinition> mSymbolDefinitions;
	};

	inline bool SymbolDefinition::operator ==(const SymbolDefinition& rhs) const
	{
		return
			(Symbol == rhs.Symbol) and
			(FieldDefinition == rhs.FieldDefinition);
	}

	inline bool SymbolDefinition::operator !=(const SymbolDefinition& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t SymbolDefinition::hash_code() const
	{
		return
			Utils::combined_hash
			(
				Symbol,
				FieldDefinition
			);
	}

	inline InterfaceDefinition::InterfaceDefinition(Interface interface) :
		mInterface(std::move(interface))
	{
	}

	inline bool InterfaceDefinition::operator ==(const InterfaceDefinition& rhs) const
	{
		return
			(mInterface == rhs.mInterface) and
			(mSymbolDefinitions == rhs.mSymbolDefinitions);
	}

	inline bool InterfaceDefinition::operator !=(const InterfaceDefinition& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t InterfaceDefinition::hash_code() const
	{
		return
			Utils::combined_hash
			(
				mInterface,
				mSymbolDefinitions
			);
	}

	inline const std::unordered_map<Symbol, SymbolDefinition>& InterfaceDefinition::GetSymbolDefinitionsBySymbol() const
	{
		return mSymbolDefinitions;
	}
};

namespace std
{
	template <>
	struct hash<Kros::Core::SymbolDefinition>
	{
		inline size_t operator ()(const Kros::Core::SymbolDefinition& obj) const
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Kros::Core::InterfaceDefinition>
	{
		inline size_t operator ()(const Kros::Core::InterfaceDefinition& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
