#ifndef Unicorn_Utils_runtime_enum_hpp
#define Unicorn_Utils_runtime_enum_hpp

#include <initializer_list>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>

#include "Unicorn/Utils/Typetraits/fast_value.hpp"

namespace Unicorn::Utils
{
	template <typename T>
	class runtime_enum_value;

	/*!
		\brief Represents an enum type created at runtime.

		Allows enum types to be created at runtime.

		\tparam T The underlying value type (similar to how a real enum has an underlying value type).
	*/
	template <typename T>
	class runtime_enum
	{
		friend Utils::runtime_enum_value<T>;

		public:
			using underlying_type = T;
			using value_type = runtime_enum_value<T>;

			runtime_enum(const runtime_enum &other) = delete;
			runtime_enum(runtime_enum &&other) = delete;

			explicit runtime_enum(std::initializer_list<std::pair<std::string_view, T>> values);
			explicit runtime_enum(const std::vector<std::pair<std::string, T>> &values);

			value_type operator[](std::string_view name) const;
			value_type operator()(underlying_type value) const;
		private:
			struct value_impl;

			std::map<std::string, value_impl> mValuesByName;
			std::map<underlying_type, const value_impl*> mValuesByValue;
	};

	/*!
		\brief Represents a possible value of an enum type created at runtime.

		\tparam T The underlying value type (similar to how a real enum has an underlying value type).
	*/
	template <typename T>
	class runtime_enum_value
	{
		friend Utils::runtime_enum<T>;

		public:
			using underlying_type = T;
			using enum_type = runtime_enum<T>;

			bool operator ==(const runtime_enum_value<T> &rhs) const;
			bool operator !=(const runtime_enum_value<T> &rhs) const;

			explicit operator underlying_type() const;

			const enum_type &get_enum() const;
			const std::string &get_name() const;
			underlying_type get_value() const;
		private:
			const typename enum_type::value_impl *mImpl;

			constexpr explicit runtime_enum_value(const typename enum_type::value_impl *impl);
	};

	template <typename T>
	struct runtime_enum<T>::value_impl
	{
		runtime_enum *Enum;
		std::string Name;
		underlying_type Value;

		inline value_impl(runtime_enum *enum_, std::string_view name, underlying_type value) :
			Enum(enum_), Name(name), Value(value)
		{
		}
	};

	template <typename T>
	runtime_enum<T>::runtime_enum(std::initializer_list<std::pair<std::string_view, underlying_type>> values)
	{
		for (const auto &value : values)
		{
			mValuesByName.emplace
			(
				std::piecewise_construct,
				std::make_tuple(value.first),
				std::make_tuple(this, value.first, value.second)
			);
		}

		for (const auto &nameValuePair : mValuesByName)
			mValuesByValue.emplace(nameValuePair.second.Value, &nameValuePair.second);
	}

	template <typename T>
	runtime_enum<T>::runtime_enum(const std::vector<std::pair<std::string, underlying_type>> &values)
	{
		for (const auto &value : values)
		{
			mValuesByName.emplace
			(
				std::piecewise_construct,
				std::make_tuple(value.first),
				std::make_tuple(this, value.first, value.second)
			);
		}

		for (const auto &nameValuePair : mValuesByName)
			mValuesByValue.emplace(nameValuePair.second.Value, &nameValuePair.second);
	}

	template <typename T>
	inline runtime_enum_value<T> runtime_enum<T>::operator[](std::string_view name) const
	{
		return value_type(&(mValuesByName.at(name)));
	}

	template <typename T>
	inline runtime_enum_value<T> runtime_enum<T>::operator()(underlying_type value) const
	{
		return value_type(mValuesByValue.at(value));
	}

	template <typename T>
	inline constexpr runtime_enum_value<T>::runtime_enum_value(const typename enum_type::value_impl *impl) :
		mImpl(impl)
	{
	}

	template <typename T>
	inline bool runtime_enum_value<T>::operator ==(const runtime_enum_value<T> &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	template <typename T>
	inline bool runtime_enum_value<T>::operator !=(const runtime_enum_value<T> &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	template <typename T>
	inline runtime_enum_value<T>::operator T() const
	{
		return get_value();
	}

	template <typename T>
	inline const runtime_enum<T> &runtime_enum_value<T>::get_enum() const
	{
		return *(mImpl->Enum);
	}

	template <typename T>
	inline const std::string &runtime_enum_value<T>::get_name() const
	{
		return mImpl->Name;
	}

	template <typename T>
	inline T runtime_enum_value<T>::get_value() const
	{
		return mImpl->Value;
	}
}

#endif
