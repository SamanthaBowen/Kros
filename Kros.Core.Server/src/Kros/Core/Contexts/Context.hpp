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

#ifndef Kros_Core_Contexts_Context_hpp
#define Kros_Core_Contexts_Context_hpp

#include <memory>

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Object.hpp>
#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	class AppInstance;
	class Domain;
	class Runtime;
	class Task;

	class Context :
		public virtual Opaque
	{
		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<Context> GetCurrent();

			Context();

			// TODO: make private
			static void SetCurrent(std::shared_ptr<Context> context);

			std::shared_ptr<Context> GetParent();
			virtual std::shared_ptr<Runtime> GetRuntime() = 0;
			virtual std::shared_ptr<AppInstance> GetAppInstance() = 0;
			virtual std::shared_ptr<Domain> GetDomain() = 0;
			virtual std::shared_ptr<Task> GetTask() = 0;
		private:
			std::shared_ptr<Context> mParent;

			virtual Context* GetContinuation() = 0;
	};

	namespace ThisContext
	{
		Object Evaluate(const Expression& expression);
	}
};

#include "Kros/Core/Tasks/Task.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"

#endif
