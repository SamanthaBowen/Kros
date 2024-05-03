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
