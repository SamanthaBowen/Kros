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

#ifndef Kros_Core_Runtimes_RuntimeSetup_hpp
#define Kros_Core_Runtimes_RuntimeSetup_hpp

#include <Kros/Utils/cloneable.hpp>

#include "Kros/Core/Symbolic/ConceptClass.hpp"

namespace Kros::Core
{
	class RuntimeSetup :
		public Utils::cloneable<RuntimeSetup>
	{
		public:
			using direct_bases = std::tuple<>;

			static Symbol symbol();
			static ConceptClass symbolic_type();

			virtual ~RuntimeSetup() = default;
	};
}

#endif
