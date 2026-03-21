#ifndef Kros_Core_Applications_AppInstance_hpp
#define Kros_Core_Applications_AppInstance_hpp

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	class Domain;

	namespace detail
	{
		template <typename T> class OpaqueClassAdaptorImpl;
		template <typename T> class Derived;
	}

	class AppInstance :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<AppInstance>;
		friend detail::Derived<AppInstance>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<AppInstance> GetCurrent();

			std::shared_ptr<Domain> GetDomain();
		private:
			std::shared_ptr<Domain> mDomain;

			AppInstance(OpaqueAccess access);
	};

	namespace ThisAppInstance
	{
		void NameOpaqueProcFunc(OpaqueProcFunc opaqueProcFunc, Symbol symbol);
	}
};

#include "Kros/Core/Domain.hpp"

#endif
