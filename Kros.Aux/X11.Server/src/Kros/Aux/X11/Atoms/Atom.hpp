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

#ifndef Kros_Aux_X11_Atom_hpp
#define Kros_Aux_X11_Atom_hpp

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/IdentifiedObject.hpp"

namespace Kros::Aux::X11
{
	namespace detail
	{
		template <typename Object>
		class ObjectManager;

		class AtomManager;
	}

	// TODO: Rename to Atom Namespace?
	enum class AtomPurpose :
		uint8_t
	{
		Selection			= 0x01,
		PropertyName		= 0x02,
		PropertyType		= 0x04,
		FontProperty		= 0x08,
		ClientMessageType	= 0x10,
		NotBuiltin			= 0x20,
	};

	constexpr AtomPurpose operator |(AtomPurpose lhs, AtomPurpose rhs)
	{
		return AtomPurpose(uint8_t(lhs) | uint8_t(rhs));
	}

	class Atom :
		public IdentifiedObject
	{
		friend class detail::ObjectManager<Atom>;
		friend class detail::AtomManager;

		public:
			const latin1 &GetName() const;
			AtomPurpose GetPurpose() const;
		private:
			latin1 mName;
			AtomPurpose mPurpose;

			Atom(uint32_t id, latin1 name, AtomPurpose purpose);
	};

	inline const latin1 &Atom::GetName() const
	{
		return mName;
	}

	inline AtomPurpose Atom::GetPurpose() const
	{
		return mPurpose;
	}
}

#endif
