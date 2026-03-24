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

#ifndef Kros_Core_Symbolic_Symbol_hpp
#define Kros_Core_Symbolic_Symbol_hpp

#include <memory>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Core
{
	class Symbol;
	class Interface;

	class Subsymbol
	{
		friend Symbol;

		public:
			Subsymbol(Symbol supersymbol, Utils::Text::utf8_view name);
			Subsymbol(Symbol supersymbol, Utils::Text::utf8&& name);

			template <size_t N>
			Subsymbol(Symbol supersymbol, const char (&name)[N]);

			~Subsymbol();

			bool operator <(const Subsymbol& rhs) const;
			bool operator >(const Subsymbol& rhs) const;
			// TODO: operator <=>

			std::string to_string() const;

			Symbol GetSupersymbol() const;
			Utils::Text::utf8 GetName() const;

			Interface GetInterface() const;
		private:
			class Impl;
			
			std::shared_ptr<Impl> mImpl;

			Subsymbol(std::shared_ptr<Impl> impl);
	};

	class Symbol
	{
		friend Subsymbol;
		friend Interface;

		public:
			template <typename S>
			friend auto& operator <<(S& lhs, const Symbol& rhs)
			{
				return lhs << rhs.to_string();
			}

			Symbol(Interface other);
			Symbol(Subsymbol other);
			~Symbol();

			explicit operator Interface() const;
			explicit operator Subsymbol() const;

			bool operator ==(const Symbol& rhs) const;
			bool operator !=(const Symbol& rhs) const;

			bool operator <(const Symbol& rhs) const;
			bool operator >(const Symbol& rhs) const;
			// TODO: operator <=>

			size_t hash_code() const;
			std::string to_string() const;

			bool GetIsInterface() const;
			bool GetIsSubsymbol() const;

			Interface GetInterface() const;
		private:
			class Impl;
			
			std::shared_ptr<Impl> mImpl;

			Symbol(std::shared_ptr<Impl> impl);
	};

	template <size_t N>
	inline Subsymbol::Subsymbol(Symbol supersymbol, const char (&name)[N]) :
		Subsymbol(std::move(supersymbol), Utils::Text::utf8_view(name))
	{
	}

	inline bool Symbol::operator ==(const Symbol& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool Symbol::operator !=(const Symbol& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t Symbol::hash_code() const
	{
		return std::hash<std::shared_ptr<Symbol::Impl>>()(mImpl);
	}
};

#include "Interface.hpp"

namespace std
{
	template <>
	struct hash<Kros::Core::Symbol>
	{
		inline size_t operator ()(const Kros::Core::Symbol& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
