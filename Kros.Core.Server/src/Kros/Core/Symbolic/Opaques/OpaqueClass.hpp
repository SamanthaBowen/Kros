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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueClass_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClass_hpp

#include "detail/OpaqueClass.hpp"

#include <Kros/Core/Symbolic/Function.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp>

#include "detail/OpaqueClassExport.hpp"
#include "detail/OpaqueClassManager.hpp"

namespace Kros::Core
{
	template <typename T>
	OpaqueClass OpaqueClass::Export()
	{
		auto opaqueClass = Create(detail::OpaqueClassExport<T>::GenerateCreation());
		// TODO: Don't use registries under the hood.
		detail::OpaqueClassManager::Register<T>(opaqueClass).detach();
		return opaqueClass;
	}
}

#endif
