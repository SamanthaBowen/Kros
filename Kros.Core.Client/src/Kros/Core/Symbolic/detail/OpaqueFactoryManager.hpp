#ifndef Kros_Core_Symbolic_detail_OpaqueFactoryManager_hpp
#define Kros_Core_Symbolic_detail_OpaqueFactoryManager_hpp

#include <iostream>
#include <Kros/Utils/registration.hpp>

#include "Kros/Core/Symbolic/Opaque.hpp"

#include "Derived.hpp"

namespace Kros::Core::detail
{
	class OpaqueManager;
	class OpaqueFactoryManager;

	class OpaqueFactory
	{
		friend OpaqueFactoryManager;

		public:
			virtual ~OpaqueFactory() = default;
		private:
			virtual std::shared_ptr<Opaque> Use(std::shared_ptr<OpaqueStub> stub) = 0;
			virtual std::shared_ptr<Opaque> UseDerived(std::shared_ptr<OpaqueStub> stub) = 0;
	};

	template <typename T>
	class OpaqueFactoryImpl final :
		public OpaqueFactory
	{
		private:
			inline virtual std::shared_ptr<Opaque> Use(std::shared_ptr<OpaqueStub> stub) override final
			{
				return std::shared_ptr<T>(new T(move(stub)));
			}

			inline virtual std::shared_ptr<Opaque> UseDerived(std::shared_ptr<OpaqueStub> stub) override final
			{
				return std::shared_ptr<Derived<T>>(new Derived<T>(move(stub)));
			}
	};

	class OpaqueFactoryManager
	{
		friend OpaqueManager;

		public:
			template <typename T>
			static Utils::registration<OpaqueClass> RegisterOpaqueClass()
			{
				return RegisterFactory(T::symbolic_type(), std::make_unique<OpaqueFactoryImpl<T>>());
			}
		private:
			static Utils::registration<OpaqueClass> RegisterFactory(OpaqueClass class_, std::unique_ptr<OpaqueFactory> factory);

			static std::shared_ptr<Opaque> Use(std::shared_ptr<OpaqueStub> stub);
	};
}

#endif
