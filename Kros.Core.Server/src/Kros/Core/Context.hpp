#ifndef Kros_Core_Context_hpp
#define Kros_Core_Context_hpp

#include <memory>

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Opaque.hpp>
#include <Kros/Core/Symbolic/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Object.hpp>
#include <Kros/Core/Symbolic/Expression.hpp>

namespace Kros::Core
{
	class Domain;
	class AppInstance;

	class Context :
		public Opaque
	{
		public:
			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<Context> GetCurrent();

			Context();

			// TODO: make private
			static void SetCurrent(std::shared_ptr<Context> context);

			std::shared_ptr<Context> GetParent();
			virtual std::shared_ptr<AppInstance> GetAppInstance() = 0;
			virtual std::shared_ptr<Domain> GetDomain() = 0;

			Object Evaluate(const Expression& expression);
		private:
			std::shared_ptr<Context> mParent;
	};

	namespace ThisContext
	{
		Object Evaluate(const Expression& expression);
	}
};

#include "Domain.hpp"
#include "Applications/AppInstance.hpp"

#endif
