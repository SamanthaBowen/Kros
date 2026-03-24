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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueManager_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueManager_hpp

#include <memory>

#include "Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueStub.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueId.hpp"

namespace Kros::Core
{
	class Opaque;
	class OpaqueClass;
	class OpaqueConcreteConstructor;
}

namespace Kros::Core::detail
{
	class OpaqueManager
	{
		public:
			static void Provide(OpaqueStub stub);
			static void Provide(OpaqueAccess access);
			static OpaqueStub UseStub(OpaqueId id);
			static OpaqueAccess UseAccess(OpaqueStub stub);

			static OpaqueAccess Create(OpaqueConcreteConstructor constructor);

			static std::shared_ptr<Opaque> GetOpaque(OpaqueAccess access);
			static std::shared_ptr<Opaque> GetOpaque(Opaque* obj);

			static void ReleaseStub(OpaqueId id);
			static void ReleaseAccess(OpaqueId id);
	};
}

#endif
