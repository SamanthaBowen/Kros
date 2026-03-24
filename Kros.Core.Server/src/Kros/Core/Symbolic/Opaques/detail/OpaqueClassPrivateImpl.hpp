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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp

#include <functional>

#include "Kros/Core/Symbolic/Object.hpp"
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	template <typename T>
	class OpaqueClassPrivate;

	class OpaqueConstructorFunc;
	class OpaqueConstructor;
	class OpaqueConstructorFuncData;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl;

	class OpaqueClassPrivateImpl :
		public Opaque
	{
		friend OpaqueClassImpl;
		friend OpaqueClassPrivate<void>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();
		private:
			OpaqueClass mObject;

			OpaqueClassPrivateImpl(OpaqueClass object);
			OpaqueClassPrivateImpl(OpaqueClass class_, OpaqueClass object);

			OpaqueConstructorFunc CreateOpaqueConstructorFunc(OpaqueConstructorFuncData data);
			void ConstructBase(OpaqueConstructor baseConstructor, OpaqueStub stub);
	};
}

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#endif
