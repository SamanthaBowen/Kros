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
		public Opaque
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
		protected:
			Context(OpaqueClass class_);
		private:
			std::shared_ptr<Context> mParent;

			virtual Context* GetContinuation() = 0;
	};

	namespace ThisContext
	{
		Object Evaluate(const Expression& expression);
	}
};

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"
#include "Kros/Core/Tasks/Task.hpp"

#endif
