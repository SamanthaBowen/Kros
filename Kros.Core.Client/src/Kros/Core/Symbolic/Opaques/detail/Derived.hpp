#ifndef Kros_Core_Symbolic_Opaques_detail_Derived_hpp
#define Kros_Core_Symbolic_Opaques_detail_Derived_hpp

#include <boost/type_traits.hpp>
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core::detail
{
	class OpaqueClassManager;

	template <typename T>
	class OpaqueClassAdaptorImpl;

	template <typename T, typename DirectBasesTuple>
	struct VirtualDirectBasesTuple;

	template <typename T, typename DirectBasesTuple>
	using VirtualDirectBasesTuple_t = VirtualDirectBasesTuple<T, DirectBasesTuple>::type;

	template <typename T, typename DirectBasesTuple>
	struct VirtualBasesTuple;

	template <typename T, typename DirectBasesTuple = T::direct_bases>
	using VirtualBasesTuple_t = VirtualBasesTuple<T, DirectBasesTuple>::type;

	template <typename... Tuples>
	using tuple_cat_t =
		decltype
		(
			std::tuple_cat
			(
				std::declval<Tuples>()...
			)
		);

	template <typename T, typename... DirectBases>
	struct VirtualDirectBasesTuple<T, std::tuple<DirectBases...>>
	{
		using type =
			tuple_cat_t
			<
				std::conditional_t<boost::is_virtual_base_of<DirectBases, T>::value, std::tuple<DirectBases>, std::tuple<>>...
			>;
	};

	template <typename T, typename... DirectBases>
	struct VirtualBasesTuple<T, std::tuple<DirectBases...>>
	{
		using type =
			tuple_cat_t
			<
				VirtualDirectBasesTuple_t<T, std::tuple<DirectBases...>>,
				VirtualBasesTuple_t<DirectBases, typename DirectBases::direct_bases>...
			>;
	};

	template <typename T>
	class Derived :
		public T
	{
		friend OpaqueClassAdaptorImpl<T>;

		private:
			template <typename Tuple>
			struct TupleTag {};

			inline Derived(OpaqueAccess access) :
				Derived(std::move(access), TupleTag<VirtualBasesTuple_t<T>> {})
			{
			}

			template <typename... VirtualBases>
			inline Derived(OpaqueAccess access, TupleTag<std::tuple<VirtualBases...>> tag) :
				VirtualBases(access)...,
				T(std::move(access))
			{
			}
	};

	template <>
	class Derived<Opaque> :
		public Opaque
	{
		friend OpaqueClassManager;

		private:
			inline Derived(OpaqueAccess access) :
				Opaque(std::move(access))
			{
			}
	};
}

#endif
