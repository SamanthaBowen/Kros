#ifndef Kros_Core_Applications_AppInstance_hpp
#define Kros_Core_Applications_AppInstance_hpp

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Opaque.hpp>
#include <Kros/Core/Symbolic/OpaqueClass.hpp>

namespace Kros::Core
{
	class Domain;

	namespace detail
	{
		template <typename T> class OpaqueFactoryImpl;
		template <typename T> class Derived;
	}

	class AppInstance :
		public virtual Opaque
	{
		friend detail::OpaqueFactoryImpl<AppInstance>;
		friend detail::Derived<AppInstance>;

		public:
			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<AppInstance> GetCurrent();

			std::shared_ptr<Domain> GetDomain();
		private:
			std::shared_ptr<Domain> mDomain;

			AppInstance(std::shared_ptr<detail::OpaqueStub> stub);
	};
};

#include "Kros/Core/Domain.hpp"

#endif
