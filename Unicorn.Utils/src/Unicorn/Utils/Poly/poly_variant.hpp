#ifndef Unicorn_Utils_Poly_poly_variant_hpp
#define Unicorn_Utils_Poly_poly_variant_hpp

#include <algorithm>
#include <type_traits>

namespace Unicorn::Utils
{
	namespace detail
	{
		constexpr bool Or()
		{
			return false;
		}

		template <typename... T>
		constexpr bool Or(bool arg0, T... argsRemaining)
		{
			return arg0 or Or(argsRemaining...);
		}

		constexpr bool And()
		{
			return true;
		}

		template <typename... T>
		constexpr bool And(bool arg0, T... argsRemaining)
		{
			return arg0 and And(argsRemaining...);
		}

		template <typename Base, typename T>
		constexpr bool is_zero_offset_base_of_v = (static_cast<Base*>((T*)0) == (Base*)0);
	}

	/*!
		\brief Similar to `std::variant`, but where all options must inherit from a common base.

		\tparam Base The base type of objects to be contained.
		\tparam Ts The variant options.
	*/
	template <typename Base, typename... Ts>
	class poly_variant
	{
		static_assert
		(
			detail::And(detail::is_zero_offset_base_of_v<Base, Ts>...),
			"Each T must have the same address as the address of it's base."
		);

		static_assert
		(
			(std::is_trivially_destructible_v<Base> && detail::And(std::is_trivially_destructible_v<Ts>...)) ||
			(std::has_virtual_destructor_v<Base>),
			"Base and each T must either be trivially destructible or have virtual destructors."
		);

		public:
			template <typename T, typename... Args>
			constexpr poly_variant(std::in_place_type_t<T> tag, Args&&... args);

			template <typename T>
			constexpr poly_variant(const std::enable_if_t<detail::Or(std::is_same_v<T, Ts>...), T> &rhs);

			template <typename T>
			constexpr poly_variant(std::enable_if_t<detail::Or(std::is_same_v<T, Ts>...), T> &&rhs);

			~poly_variant();

			operator Base &();
			operator const Base &() const;
			Base &operator *();
			const Base &operator *() const;
			Base *operator ->();
			const Base *operator ->() const;
		private:
			std::aligned_storage_t<std::max({ sizeof(Ts)... }), std::max({ alignof(Ts)... })> mStorage;
	};

	template <typename T, typename Base, typename... Ts>
	constexpr T &get(poly_variant<Base, Ts...> &variant)
	{
		return dynamic_cast<T&>((Base&)(variant));
	}

	template <typename T, typename Base, typename... Ts>
	constexpr T *get_if(poly_variant<Base, Ts...> *variant)
	{
		return dynamic_cast<T*>(&(Base&)(*variant));
	}

	template <typename Base, typename... Ts>
	template <typename T, typename... Args>
	constexpr poly_variant<Base, Ts...>::poly_variant
	(
		std::in_place_type_t<T> tag,
		Args&&... args
	)
	{
		static_assert(detail::Or(std::is_same_v<T, Ts>...), "T must be one the supported types in Ts.");

		new (&mStorage) T(std::forward<Args>(args)...);
	}

	template <typename Base, typename... Ts>
	template <typename T>
	constexpr poly_variant<Base, Ts...>::poly_variant(const std::enable_if_t<detail::Or(std::is_same_v<T, Ts>...), T> &rhs)
	{
		new (&mStorage) T(rhs);
	}

	template <typename Base, typename... Ts>
	template <typename T>
	constexpr poly_variant<Base, Ts...>::poly_variant(std::enable_if_t<detail::Or(std::is_same_v<T, Ts>...), T> &&rhs)
	{
		new (&mStorage) T(std::move(rhs));
	}

	template <typename Base, typename... Ts>
	poly_variant<Base, Ts...>::~poly_variant()
	{
		(*this)->~Base();
	}

	template <typename Base, typename... Ts>
	poly_variant<Base, Ts...>::operator Base &()
	{
		return *(*this);
	}

	template <typename Base, typename... Ts>
	poly_variant<Base, Ts...>::operator const Base &() const
	{
		return *(*this);
	}

	template <typename Base, typename... Ts>
	Base &poly_variant<Base, Ts...>::operator *()
	{
		return *reinterpret_cast<Base*>(&mStorage);
	}

	template <typename Base, typename... Ts>
	const Base &poly_variant<Base, Ts...>::operator *() const
	{
		return *reinterpret_cast<const Base*>(&mStorage);
	}

	template <typename Base, typename... Ts>
	Base *poly_variant<Base, Ts...>::operator ->()
	{
		return reinterpret_cast<Base*>(&mStorage);
	}

	template <typename Base, typename... Ts>
	const Base *poly_variant<Base, Ts...>::operator ->() const
	{
		return reinterpret_cast<const Base*>(&mStorage);
	}
}

#endif
