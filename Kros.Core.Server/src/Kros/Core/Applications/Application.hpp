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

#ifndef Kros_Core_Applications_Application_hpp
#define Kros_Core_Applications_Application_hpp

#include <future>
#include <Kros/Utils/Poly/poly_any.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>
#include "Kros/Core/Runtimes/RuntimeSetup.hpp"
#include "Kros/Core/Tasks/TaskClass.hpp"

namespace Kros::Core
{
	class AppInstance;

	class Application :
		public Opaque
	{
		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Application(Utils::poly_any<RuntimeSetup> initialRuntimeSetup);
			Application(std::unordered_set<Symbol> instanceNamedOpaqueProcFuncSymbols, Utils::poly_any<RuntimeSetup> initialRuntimeSetup);

			Application
			(
				std::unordered_set<TaskClass> taskClasses,
				std::unordered_set<Symbol> instanceNamedOpaqueProcFuncSymbols,
				Utils::poly_any<RuntimeSetup> initialRuntimeSetup
			);

			const std::unordered_set<TaskClass>& GetTaskClasses() const;

			// TODO: Replace with exported App Instance info
			// Instance Opaque Proc Funcs
			const std::unordered_set<Symbol>& GetInstanceNamedOpaqueProcFuncSymbols() const;
			std::future<OpaqueProcFunc> GetInstanceNamedOpaqueProcFunc(Symbol symbol);

			const Utils::poly_any<RuntimeSetup>& GetInitialRuntimeSetup() const;
			// TODO: GetSpecifiedPermissions
		private:
			std::unordered_set<TaskClass> mTaskClasses;
			std::unordered_set<Symbol> mInstanceNamedOpaqueProcFuncSymbols;
			Utils::poly_any<RuntimeSetup> mInitialRuntimeSetup;

			std::shared_ptr<AppInstance> CreateAppInstance();
	};

	inline const std::unordered_set<TaskClass>& Application::GetTaskClasses() const
	{
		return mTaskClasses;
	}

	inline const std::unordered_set<Symbol>& Application::GetInstanceNamedOpaqueProcFuncSymbols() const
	{
		return mInstanceNamedOpaqueProcFuncSymbols;
	}

	inline const Utils::poly_any<RuntimeSetup>& Application::GetInitialRuntimeSetup() const
	{
		return mInitialRuntimeSetup;
	}
}

#endif
