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

#ifndef Kros_Core_Symbolic_Interface_hpp
#define Kros_Core_Symbolic_Interface_hpp

#include <memory>

namespace Kros::Core
{
	struct Id;
	struct MajorVersion;
	class Symbol;
	class Subsymbol;

	class Interface
	{
		friend Symbol;
		friend Subsymbol;

		public:
			Interface(Id id, MajorVersion version);
			~Interface();

			bool operator ==(const Interface& rhs) const;
			bool operator !=(const Interface& rhs) const;

			bool operator <(const Interface& rhs) const;
			bool operator <=(const Interface& rhs) const;
			bool operator >(const Interface& rhs) const;
			bool operator >=(const Interface& rhs) const;
			// TODO: operator <=>

			size_t hash_code() const;
			std::string to_string() const;

			Id GetId() const;
			MajorVersion GetVersion() const;
		private:
			class Impl;

			std::shared_ptr<Impl> mImpl;

			Interface(std::shared_ptr<Impl> impl);
	};
	
	inline bool Interface::operator ==(const Interface& rhs) const
	{
		return mImpl == rhs.mImpl;
	}
	
	inline bool Interface::operator !=(const Interface& rhs) const
	{
		return mImpl != rhs.mImpl;
	}
	
	inline size_t Interface::hash_code() const
	{
		return std::hash<std::shared_ptr<Interface::Impl>>()(mImpl);
	}
};

#include "Kros/Core/Misc/Id.hpp"
#include "Kros/Core/Misc/MajorVersion.hpp"

namespace std
{
	template <>
	struct hash<Kros::Core::Interface>
	{
		inline size_t operator ()(const Kros::Core::Interface& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
