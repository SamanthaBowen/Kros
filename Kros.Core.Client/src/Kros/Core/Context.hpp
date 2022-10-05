#ifndef Kros_Core_Context_hpp
#define Kros_Core_Context_hpp

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Opaque.hpp>
#include <Kros/Core/Symbolic/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Object.hpp>
#include <Kros/Core/Symbolic/Expression.hpp>

namespace Kros::Core
{
	class AppInstance;
	class Domain;

	namespace detail
	{
		template <typename T> class OpaqueFactoryImpl;
		template <typename T> class Derived;
	}

	class Context :
		public virtual Opaque
	{
		friend detail::OpaqueFactoryImpl<Context>;
		friend detail::Derived<Context>;

		public:
			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<Context> GetCurrent();

			// TODO: std::shared_ptr<Context> GetParent();
			std::shared_ptr<AppInstance> GetAppInstance();
			std::shared_ptr<Domain> GetDomain();
		private:
			std::shared_ptr<AppInstance> mAppInstance;
			std::shared_ptr<Domain> mDomain;

			Context(std::shared_ptr<detail::OpaqueStub> stub);
	};

	namespace ThisContext
	{
		Object Evaluate(const Expression& expression);
	}
};

#include "Domain.hpp"
#include "Applications/AppInstance.hpp"

#endif
