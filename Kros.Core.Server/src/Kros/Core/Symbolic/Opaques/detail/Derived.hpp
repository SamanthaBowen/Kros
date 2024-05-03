#ifndef Kros_Core_Symbolic_Opaques_detail_Derived_hpp
#define Kros_Core_Symbolic_Opaques_detail_Derived_hpp

#include <boost/type_traits/is_virtual_base_of.hpp>

#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "SymbolicConstruct.hpp"

namespace Kros::Core::detail
{
	class OpaqueClassManager;

	template <typename T, typename Enabled>
	class OpaqueClassAdaptorImpl;

	template <typename T, typename Enabled = void>
	class Derived;

	template <typename T>
	class Derived<T, std::enable_if_t<boost::is_virtual_base_of<Opaque, T>::value>> :
		public T
	{
		template <typename U, typename Enabled>
		friend class detail::OpaqueClassAdaptorImpl;

		private:
			inline Derived(OpaqueConcreteConstructor constructor) :
				Opaque(std::move(constructor)),
				T(ExtractSymbolicConstructorArg<T>(Opaque::GetStub().mImpl->template GetConstructor<T>()))
			{
			}
	};

	template <typename T>
	class Derived<T, std::enable_if_t<!boost::is_virtual_base_of<Opaque, T>::value>> :
		public T
	{
		template <typename U, typename Enabled>
		friend class detail::OpaqueClassAdaptorImpl;

		private:
			inline Derived(OpaqueConcreteConstructor constructor) :
				T(ExtractSymbolicConstructorArg<T>(std::move(constructor)))
			{
			}
	};

	template <>
	class Derived<Opaque> :
		public Opaque
	{
		friend detail::OpaqueClassManager;

		private:
			inline Derived(OpaqueConcreteConstructor constructor) :
				Opaque(std::move(constructor))
			{
			}
	};
}

#endif
