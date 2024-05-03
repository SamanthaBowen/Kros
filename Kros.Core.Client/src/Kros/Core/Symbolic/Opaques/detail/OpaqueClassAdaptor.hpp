#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassAdaptor_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassAdaptor_hpp

#include <iostream>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Derived.hpp"

namespace Kros::Core::detail
{
	class OpaqueClassManager;

	class OpaqueClassAdaptor
	{
		friend OpaqueClassManager;

		public:
			virtual ~OpaqueClassAdaptor() = default;
		private:
			virtual std::shared_ptr<Opaque> Use(OpaqueAccess access) = 0;
			virtual std::shared_ptr<Opaque> UseDerived(OpaqueAccess access) = 0;
	};

	template <typename T>
	class OpaqueClassAdaptorImpl final :
		public OpaqueClassAdaptor
	{
		private:
			inline virtual std::shared_ptr<Opaque> Use(OpaqueAccess access) override final
			{
				return std::shared_ptr<T>(new T(std::move(access)));
			}

			inline virtual std::shared_ptr<Opaque> UseDerived(OpaqueAccess access) override final
			{
				return std::shared_ptr<Derived<T>>(new Derived<T>(std::move(access)));
			}
	};
}

#endif
