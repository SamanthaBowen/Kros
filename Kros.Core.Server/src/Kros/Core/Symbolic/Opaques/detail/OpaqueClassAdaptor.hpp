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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassAdaptor_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassAdaptor_hpp

#include <iostream>
#include <type_traits>

#include "SymbolicConstruct.hpp"

namespace Kros::Core
{
	class Opaque;
}

namespace Kros::Core::detail
{
	class OpaqueClassManager;

	class OpaqueClassAdaptor
	{
		friend OpaqueClassManager;

		public:
			virtual ~OpaqueClassAdaptor() = default;
		private:
			virtual std::shared_ptr<Opaque> Construct(OpaqueConcreteConstructor constructor) = 0;
			virtual std::shared_ptr<Opaque> ConstructDerived(OpaqueConcreteConstructor constructor) = 0;
	};

	template <typename T, typename Enabled = void>
	class OpaqueClassAdaptorImpl;

	template <typename T>
	class OpaqueClassAdaptorImpl<T, std::enable_if_t<is_symbolic_constructible_v<T> and !std::is_abstract_v<T>>> final :
		public OpaqueClassAdaptor
	{
		private:
			inline virtual std::shared_ptr<Opaque> Construct(OpaqueConcreteConstructor constructor) override final;
			inline virtual std::shared_ptr<Opaque> ConstructDerived(OpaqueConcreteConstructor constructor) override final;
	};

	template <typename T>
	class OpaqueClassAdaptorImpl<T, std::enable_if_t<is_symbolic_constructible_v<T> and std::is_abstract_v<T>>> final :
		public OpaqueClassAdaptor
	{
		private:
			inline virtual std::shared_ptr<Opaque> Construct(OpaqueConcreteConstructor constructor) override final;
			inline virtual std::shared_ptr<Opaque> ConstructDerived(OpaqueConcreteConstructor constructor) override final;
	};

	template <typename T>
	class OpaqueClassAdaptorImpl<T, std::enable_if_t<!is_symbolic_constructible_v<T>>> final :
		public OpaqueClassAdaptor
	{
		private:
			inline virtual std::shared_ptr<Opaque> Construct(OpaqueConcreteConstructor constructor) override final;
			inline virtual std::shared_ptr<Opaque> ConstructDerived(OpaqueConcreteConstructor constructor) override final;
	};
}

#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>

#include "Derived.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	inline std::shared_ptr<Opaque> OpaqueClassAdaptorImpl<T, std::enable_if_t<is_symbolic_constructible_v<T> and !std::is_abstract_v<T>>>::Construct(OpaqueConcreteConstructor constructor)
	{
		return std::shared_ptr<T>(new T(ExtractSymbolicConstructorArg<T>(std::move(constructor))));
	}

	template <typename T>
	inline std::shared_ptr<Opaque> OpaqueClassAdaptorImpl<T, std::enable_if_t<is_symbolic_constructible_v<T> and !std::is_abstract_v<T>>>::ConstructDerived(OpaqueConcreteConstructor constructor)
	{
		return std::shared_ptr<Derived<T>>(new Derived<T>(std::move(constructor)));
	}

	template <typename T>
	inline std::shared_ptr<Opaque> OpaqueClassAdaptorImpl<T, std::enable_if_t<is_symbolic_constructible_v<T> and std::is_abstract_v<T>>>::Construct(OpaqueConcreteConstructor constructor)
	{
		throw std::logic_error("Server-side abstract class can not be instantiated.");
	}

	template <typename T>
	inline std::shared_ptr<Opaque> OpaqueClassAdaptorImpl<T, std::enable_if_t<is_symbolic_constructible_v<T> and std::is_abstract_v<T>>>::ConstructDerived(OpaqueConcreteConstructor constructor)
	{
		throw std::logic_error("Server-side abstract class can not be derived.");
	}

	template <typename T>
	inline std::shared_ptr<Opaque> OpaqueClassAdaptorImpl<T, std::enable_if_t<!is_symbolic_constructible_v<T>>>::Construct(OpaqueConcreteConstructor constructor)
	{
		throw std::logic_error("Server-side unconstructable class is unconstructable.");
	}

	template <typename T>
	inline std::shared_ptr<Opaque> OpaqueClassAdaptorImpl<T, std::enable_if_t<!is_symbolic_constructible_v<T>>>::ConstructDerived(OpaqueConcreteConstructor constructor)
	{
		throw std::logic_error("Server-side unconstructable class is unconstructable.");
	}
}

#endif
