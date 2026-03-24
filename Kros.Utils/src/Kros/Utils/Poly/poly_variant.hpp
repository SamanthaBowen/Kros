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

#ifndef Kros_Utils_Poly_poly_variant_hpp
#define Kros_Utils_Poly_poly_variant_hpp

#include <algorithm>
#include <stdexcept>
#include <type_traits>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename Base, typename T>
		constexpr bool is_zero_offset_base_of_v = (static_cast<Base*>((T*)0) == (Base*)0);
	}

	// TODO: Maybe allow empty variants under the correct circumstances (e.g. std::monostate_t as a variant option).
	// TODO: Deduce common base?

	/*!
		\ingroup Kros_Cpp_Utils
		\brief Similar to `std::variant`, but where all options must inherit from a common base.

		\tparam Base The base type of objects to be contained.
		\tparam Ts The variant options.
	*/
	template <typename Base, typename... Ts>
	class poly_variant
	{
		static_assert
		(
			(detail::is_zero_offset_base_of_v<Base, Ts> and ...),
			"Each T must have the same address as the address of it's base."
		);

		static_assert
		(
			(std::is_trivially_destructible_v<Base> and (std::is_trivially_destructible_v<Ts> and ...)) or
			(std::has_virtual_destructor_v<Base>),
			"Base and each T must either be trivially destructible or have virtual destructors."
		);

		public:
			// TODO: Accept variants of any configuration.
			constexpr poly_variant(const poly_variant &other);
			constexpr poly_variant(poly_variant &&other);

			template <typename T, typename... Args>
			constexpr poly_variant(std::in_place_type_t<T> tag, Args&&... args);

			template <typename T, typename Enabled = std::enable_if_t<(std::is_same_v<T, Ts> or ...)>>
			constexpr poly_variant(const T &rhs);

			template <typename T, typename Enabled = std::enable_if_t<(std::is_same_v<T, Ts> or ...)>>
			constexpr poly_variant(T &&rhs);

			~poly_variant();

			operator Base &();
			operator const Base &() const;
			Base &operator *();
			const Base &operator *() const;
			Base *operator ->();
			const Base *operator ->() const;
		private:
			std::aligned_storage_t<std::max({ sizeof(Ts)... }), std::max({ alignof(Ts)... })> mStorage;

			template <typename OtherT>
			constexpr bool try_initialize(const poly_variant &other);

			template <typename OtherT>
			constexpr bool try_initialize(poly_variant &&other);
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

	template <typename T, typename Base, typename... Ts>
	constexpr const T &get(const poly_variant<Base, Ts...> &variant)
	{
		return dynamic_cast<T&>((Base&)(variant));
	}

	template <typename T, typename Base, typename... Ts>
	constexpr const T *get_if(const poly_variant<Base, Ts...> *variant)
	{
		return dynamic_cast<T*>(&(Base&)(*variant));
	}

	template <typename Base, typename... Ts>
	constexpr poly_variant<Base, Ts...>::poly_variant(const poly_variant &other)
	{
		if (!(try_initialize<Ts>(other) or ...))
			throw std::logic_error("Other poly_variant is not one of the chosen types.");
	}

	template <typename Base, typename... Ts>
	constexpr poly_variant<Base, Ts...>::poly_variant(poly_variant &&other)
	{
		if (!(try_initialize<Ts>(std::move(other)) or ...))
			throw std::logic_error("Other poly_variant is not one of the chosen types.");
	}

	template <typename Base, typename... Ts>
	template <typename OtherT>
	constexpr bool poly_variant<Base, Ts...>::try_initialize(const poly_variant &other)
	{
		if (const OtherT *otherObj = get_if<OtherT>(&other))
		{
			new (&mStorage) OtherT(*otherObj);
			return true;
		}
		else
			return false;
	}

	template <typename Base, typename... Ts>
	template <typename OtherT>
	constexpr bool poly_variant<Base, Ts...>::try_initialize(poly_variant &&other)
	{
		if (OtherT *otherObj = get_if<OtherT>(&other))
		{
			new (&mStorage) OtherT(std::move(*otherObj));
			return true;
		}
		else
			return false;
	}

	template <typename Base, typename... Ts>
	template <typename T, typename... Args>
	constexpr poly_variant<Base, Ts...>::poly_variant
	(
		std::in_place_type_t<T> tag,
		Args&&... args
	)
	{
		static_assert((std::is_same_v<T, Ts> or ...), "T must be one the supported types in Ts.");

		new (&mStorage) T(std::forward<Args>(args)...);
	}

	template <typename Base, typename... Ts>
	template <typename T, typename Enabled>
	constexpr poly_variant<Base, Ts...>::poly_variant(const T &rhs)
	{
		new (&mStorage) T(rhs);
	}

	template <typename Base, typename... Ts>
	template <typename T, typename Enabled>
	constexpr poly_variant<Base, Ts...>::poly_variant(T &&rhs)
	{
		new (&mStorage) T(std::move(rhs));
	}

	template <typename Base, typename... Ts>
	poly_variant<Base, Ts...>::~poly_variant()
	{
		reinterpret_cast<Base*>(&mStorage)->~Base();
	}

	template <typename Base, typename... Ts>
	poly_variant<Base, Ts...>::operator Base &()
	{
		return *reinterpret_cast<Base*>(&mStorage);
	}

	template <typename Base, typename... Ts>
	poly_variant<Base, Ts...>::operator const Base &() const
	{
		return *reinterpret_cast<const Base*>(&mStorage);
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
