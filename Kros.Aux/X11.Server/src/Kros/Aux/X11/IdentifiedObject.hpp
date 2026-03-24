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

#ifndef Kros_Aux_X11_IdentifiedObject_hpp
#define Kros_Aux_X11_IdentifiedObject_hpp

#include <cstdint>

namespace Kros::Aux::X11
{
	class IdentifiedObject
	{
		public:
			uint32_t GetId() const;
		protected:
			IdentifiedObject(uint32_t id);
		private:
			uint32_t mId;
	};

	inline IdentifiedObject::IdentifiedObject(uint32_t id) :
		mId(id)
	{
	}

	inline uint32_t IdentifiedObject::GetId() const
	{
		return mId;
	}
}

#endif
