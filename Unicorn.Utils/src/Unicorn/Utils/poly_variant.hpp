#ifndef Unicorn_Utils_poly_variant_hpp
#define Unicorn_Utils_poly_variant_hpp

#include <algorithm>
#include <type_traits>

namespace Unicorn
{
namespace Utils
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
			return arg0 || Or(argsRemaining...);
		}

		constexpr bool And()
		{
			return true;
		}

		template <typename... T>
		constexpr bool And(bool arg0, T... argsRemaining)
		{
			return arg0 && And(argsRemaining...);
		}

		template <typename Base, typename T>
		constexpr bool is_zero_offset_base_of_v = (static_cast<Base*>((Ts*)0) == (Base*)0);
	}

	template <typename Base, typename... Ts>
	class poly_variant;

	template <typename Base, typename... Ts>
	class poly_variant
	<
		std::enable_if_t
		<
			And(is_zero_offset_base_of_v<Base, Ts>...) &&
			(
				(std::is_trivially_destructible_v<Base> && And(std::is_trivially_destructible_v<Ts>...)) ||
				(std::has_virtual_destructor_v<Base>)
			),
			Base
		>, Ts...
	>
	{
		public:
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
			std::aligned_storage_t<std::max(sizeof(Ts)...), std::max(alignof(Ts)...)> mStorage;
	};

	template <typename T>
	constexpr poly_variant::poly_variant(const std::enable_if<Or(std::is_same_v<T, Ts>...), T> &rhs)
	{
		new (&mStorage) T(rhs);
	}

	template <typename T>
	constexpr poly_variant::poly_variant(std::enable_if<Or(std::is_same_v<T, Ts>...), T> &&rhs)
	{
		new (&mStorage) T(move(rhs));
	}

	poly_variant::~poly_variant()
	{
		(*this)->~Base();
	}

	poly_variant::operator Base &()
	{
		return *(*this);
	}

	poly_variant::operator const Base &() const
	{
		return *(*this);
	}

	Base &poly_variant::operator *()
	{
		return *reinterpret_cast<Base*>(&mStorage);
	}

	const Base &poly_variant::operator *() const
	{
		return *reinterpret_cast<const Base*>(&mStorage);
	}

	Base *poly_variant::operator ->()
	{
		return reinterpret_cast<Base*>(&mStorage);
	}

	const Base *poly_variant::operator ->() const
	{
		return reinterpret_cast<const Base*>(&mStorage);
	}
}
}

#endif
