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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassAdaptor_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassAdaptor_hpp

#include <iostream>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Derived.hpp"

namespace Kros::Core::detail
{
	class OpaqueClassManager;

	class OpaqueClassAdaptor
	{
		friend OpaqueClassManager;

		public:
			virtual ~OpaqueClassAdaptor() = default;
		private:
			virtual std::shared_ptr<Opaque> Use(OpaqueAccess access) = 0;
			virtual std::shared_ptr<Opaque> UseDerived(OpaqueAccess access) = 0;
	};

	template <typename T>
	class OpaqueClassAdaptorImpl final :
		public OpaqueClassAdaptor
	{
		private:
			inline virtual std::shared_ptr<Opaque> Use(OpaqueAccess access) override final
			{
				return std::shared_ptr<T>(new T(std::move(access)));
			}

			inline virtual std::shared_ptr<Opaque> UseDerived(OpaqueAccess access) override final
			{
				return std::shared_ptr<Derived<T>>(new Derived<T>(std::move(access)));
			}
	};
}

#endif
