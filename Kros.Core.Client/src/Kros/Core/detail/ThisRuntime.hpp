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

#ifndef Kros_Core_detail_ThisRuntime_hpp
#define Kros_Core_detail_ThisRuntime_hpp

#include <memory>
#include <Kros/Core/Contexts/DelegatedEvaluation.hpp>
#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	namespace detail
	{
		class Channel;
		class OpaqueManagerImpl;
	}

	namespace ThisRuntime::detail
	{
		[[nodiscard]] std::shared_ptr<Core::detail::Channel> GetCurrentChannel();

		Core::detail::OpaqueManagerImpl& GetOpaqueManagerImpl();
		[[nodiscard]] OpaqueId GetOpaqueClassOpaqueId();
		[[nodiscard]] OpaqueClass GetOpaqueClass(OpaqueId id);
		Object Invoke(OpaqueId opaqueProcFuncId, Object argument);
		void ReleaseOpaqueStub(OpaqueId id);
		void ReleaseOpaqueAccess(OpaqueId id);
		OpaqueAccess CreateRuntimeOpaqueProcFunc();
		void ReturnDelegatedEvaluation(Object result);
		void ThrowDelegatedEvaluation(/* TODO: Exception */);
		void NameAppInstanceOpaqueProcFunc(OpaqueId opaqueProcFuncId, Symbol symbol);

		[[nodiscard]] std::shared_ptr<Context> GetCurrentContext();
	}
}

#endif
