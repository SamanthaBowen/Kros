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

#ifndef Kros_Aux_Editing_Delta_hpp
#define Kros_Aux_Editing_Delta_hpp

#include <memory>

namespace Kros::Aux::Editing
{
	class Command;

	class Delta
	{
		public:
			virtual ~Delta() = default;

			virtual void Apply() = 0;
			virtual void Unapply() = 0;
	};
}

#endif
