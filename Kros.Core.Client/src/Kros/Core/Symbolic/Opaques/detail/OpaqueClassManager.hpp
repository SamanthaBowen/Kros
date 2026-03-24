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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp

#include <iostream>
#include <cupl/registries/registration.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "OpaqueClassAdaptor.hpp"

namespace Kros::Core::detail
{
	class OpaqueManagerImpl;

	class OpaqueClassManager
	{
		friend OpaqueManagerImpl;

		public:
			template <typename T>
			static cupl::registration<OpaqueClass> Register()
			{
				return Register(T::symbolic_type(), std::make_unique<OpaqueClassAdaptorImpl<T>>());
			}
		private:
			static cupl::registration<OpaqueClass> Register(OpaqueClass class_, std::unique_ptr<OpaqueClassAdaptor> adaptor);

			static std::shared_ptr<Opaque> Use(OpaqueAccess access);

			static std::shared_ptr<Opaque> TryUseAdaptor(const OpaqueClass& class_, OpaqueAccess& access);
			static std::shared_ptr<Opaque> TryUseDerivedAdaptor(const OpaqueClass& class_, OpaqueAccess& access);
			static std::shared_ptr<Opaque> TryUseDerivedNearestAdaptor(const OpaqueClass& class_, OpaqueAccess& access);
	};
}

#endif
