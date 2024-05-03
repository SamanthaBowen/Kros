#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassExport_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassExport_hpp

#include <set>
#include <tuple>
#include <type_traits>
#include <utility>

#include <Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassCreation.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "SymbolicConstruct.hpp"

namespace Kros::Core::detail
{
	template <typename T, typename Enabled = void>
	struct has_symbolic_type :
		public std::bool_constant<false>
	{
	};

	template <typename T>
	struct has_symbolic_type<T, std::void_t<decltype(T::symbolic_type())>> :
		public std::bool_constant<true>
	{
	};

	template <typename T>
	class is_symbolic_standard_constructible :
		public std::bool_constant<is_symbolic_constructible_v<T> and std::is_constructible_v<T, Object>>
	{
	};

	template <typename T>
	inline static const bool has_symbolic_type_v = has_symbolic_type<T>::value;

	template <typename T>
	inline static const bool is_symbolic_standard_constructible_v = is_symbolic_standard_constructible<T>::value;

	template <typename Tuple, typename Enabled = void>
	struct filter_symbolic;

	template <typename T0, typename... TRest>
	struct filter_symbolic<std::tuple<T0, TRest...>, std::enable_if_t<has_symbolic_type_v<T0>>>
	{
		using type = decltype(std::tuple_cat(std::declval<std::tuple<T0>>(), std::declval<filter_symbolic<std::tuple<TRest...>>>()));
	};

	template <typename T0, typename... TRest>
	struct filter_symbolic<std::tuple<T0, TRest...>, std::enable_if_t<!has_symbolic_type_v<T0>>>
	{
		using type = typename filter_symbolic<std::tuple<TRest...>>::type;
	};

	template <>
	struct filter_symbolic<std::tuple<>, void>
	{
		using type = std::tuple<>;
	};

	template <typename Tuple>
	using filter_symbolic_t = typename filter_symbolic<Tuple>::type;

	template <typename T, typename Enabled = void>
	struct has_class_initializer :
		public std::bool_constant<false>
	{
	};

	template <typename T>
	struct has_class_initializer
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::initialize_class(std::declval<OpaqueClassPrivate<T>>())), OpaqueClassInit>
		>
	> :
		public std::bool_constant<true>
	{
	};

	template <typename T>
	inline static const bool has_class_initializer_v = has_class_initializer<T>::value;

	template <typename T, typename Enabled = void>
	struct has_initializer :
		public std::bool_constant<false>
	{
	};

	template <typename T>
	struct has_initializer<T, std::void_t<decltype(std::declval<T>().initialize())>> :
		public std::bool_constant<true>
	{
	};

	template <typename T>
	inline static const bool has_initializer_v = has_initializer<T>::value;

	struct TrivialImplementation {};

	using FunctionOrTrivial = std::variant<TrivialImplementation, Function>;
	using OpaqueProcFuncOrTrivial = std::variant<TrivialImplementation, OpaqueProcFunc>;

	template <typename T>
	class OpaqueClassExport;

	class OpaqueClassExportImpl
	{
		template <typename T>
		friend class detail::OpaqueClassExport;

		private:
			static std::optional<OpaqueConstructorFunc> GenerateConstructorFunction
			(
				OpaqueClassPrivate<void> classPrivate,
				ConstructorInfo constructorInfo,
				std::variant<TrivialImplementation, Function> implementation
			);

			static OpaqueClassInit GenerateInit
			(
				std::variant<TrivialImplementation, OpaqueProcFunc> initializer,
				std::optional<OpaqueConstructorFunc> standardConstructorFunction
			);
	};

	template <typename T>
	class OpaqueClassExport
	{
		private:
			using symbolic_direct_bases = filter_symbolic_t<typename T::direct_bases>;

			template <typename BasesTuple>
			struct tag {};

			inline static std::set<OpaqueClass> GetDirectBases()
			{
				return GetDirectBases(tag<symbolic_direct_bases> {});
			}

			template <typename... Bases>
			inline static std::set<OpaqueClass> GetDirectBases(tag<std::tuple<Bases...>>)
			{
				return { Bases::symbolic_type()... };
			}

			inline static OpaqueClassInfo GetInfo()
			{
				return OpaqueClassInfo(GetDirectBases());
			}

			// _opaqueclass->void!
			inline static OpaqueProcFuncOrTrivial GenerateInitializer()
			{
				if constexpr (has_initializer_v<T>)
					static_assert(!has_initializer_v<T>, "Server-side out-of-constructor initializers not yet supported.");
				else
					return TrivialImplementation {};
			}

			// opaquestubof(_opaqueclass)->nothing->void!
			template <typename... Bases>
			inline static Function GenerateNontrivialStandardConstructorFunctionImplementation(const OpaqueClassPrivate<void>& classPrivate, tag<std::tuple<Bases...>>)
			{
				return
					OpaqueProcFunc::ExportCurriedProcedure<void (OpaqueStub, const Object&)>
					(
						[&classPrivate](OpaqueStub stub, const Object& arg) -> void
						{
							(classPrivate.ConstructBase(stub, T::template get_base_constructor<Bases>(arg)), ...);
						}
					);
			}

			// opaquestubof(_opaqueclass)->nothing->void!
			inline static FunctionOrTrivial GenerateStandardConstructorFunctionImplementation(const OpaqueClassPrivate<void>& classPrivate)
			{
				const auto& directBases = GetDirectBases();

				if (directBases.size() <= 0)
				{
					/*
						Server-side construction is already handled just by creation, and Core server stuff will never have bases outside of Core server,
						so just have no-op implementation.
					*/
					return TrivialImplementation {};
				}
				else
					return GenerateNontrivialStandardConstructorFunctionImplementation(classPrivate, tag<symbolic_direct_bases> {});
			}

			// nullable(nothing->constructor(_opaqueclass))
			inline static std::optional<OpaqueConstructorFunc> GenerateStandardConstructorFunction(const OpaqueClassPrivate<void>& classPrivate)
			{
				if constexpr (is_symbolic_standard_constructible_v<T>)
				{
					return
						OpaqueClassExportImpl::GenerateConstructorFunction
						(
							classPrivate,
							ConstructorInfo { !std::is_final_v<T>, !std::is_abstract_v<T> },
							GenerateStandardConstructorFunctionImplementation(classPrivate)
						);
				}
				else
					return std::nullopt;
			}

			inline static OpaqueClassInit GenerateInit(OpaqueClassPrivate<void> classPrivate)
			{
				if constexpr (has_class_initializer_v<T>)
					return T::initialize_class(OpaqueClassPrivate<T>(std::move(classPrivate)));
				else
				{
					return
						OpaqueClassExportImpl::GenerateInit
						(
							GenerateInitializer(),
							GenerateStandardConstructorFunction(classPrivate)
						);
				}
			}
		public:
			inline static OpaqueClassCreation GenerateCreation()
			{
				return OpaqueClassCreation { GetInfo(), OpaqueProcFunc(&GenerateInit) };
			}
	};
}

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#endif
