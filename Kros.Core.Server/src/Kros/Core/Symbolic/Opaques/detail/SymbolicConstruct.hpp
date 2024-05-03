#ifndef Kros_Core_Symbolic_Opaques_detail_SymbolicConstruct_hpp
#define Kros_Core_Symbolic_Opaques_detail_SymbolicConstruct_hpp

#include <type_traits>

#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>

namespace Kros::Core::detail
{
	template <typename T, typename Enable = void>
	struct SymbolicConstructorArgExtractor;

	template <typename T>
	struct SymbolicConstructorArgExtractor<T, std::enable_if_t<std::is_constructible_v<T, OpaqueConcreteConstructor>>>
	{
		inline OpaqueConcreteConstructor operator()(OpaqueConcreteConstructor&& constructor) const
		{
			return std::move(constructor);
		}
	};

	template <typename T>
	struct SymbolicConstructorArgExtractor<T, std::enable_if_t<!std::is_constructible_v<T, OpaqueConcreteConstructor> and std::is_constructible_v<T, Object>>>
	{
		inline Object operator()(OpaqueConcreteConstructor&& constructor) const
		{
			static auto standardConstructorFunction = T::symbolic_type().GetStandardConstructorFunction();

			if (standardConstructorFunction == constructor.GetFunction())
				return std::move(constructor.Argument);
			else
				throw std::invalid_argument("Wrong opaqueconstructorfunc.");
		}
	};

	template <typename T>
	inline auto ExtractSymbolicConstructorArg(OpaqueConcreteConstructor&& constructor)
	{
		return SymbolicConstructorArgExtractor<T>()(std::move(constructor));
	}

	template <typename T, typename Enable = void>
	class is_symbolic_constructible :
		public std::bool_constant<false>
	{
	};

	template <typename T>
	class is_symbolic_constructible<T, std::void_t<decltype(SymbolicConstructorArgExtractor<T>()(std::declval<OpaqueConcreteConstructor>()))>> :
		public std::bool_constant<true>
	{
	};

	template <typename T>
	inline static const bool is_symbolic_constructible_v = is_symbolic_constructible<T>::value;
}

#endif
