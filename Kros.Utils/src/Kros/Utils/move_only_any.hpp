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

#ifndef Kros_Utils_move_only_any_hpp
#define Kros_Utils_move_only_any_hpp

#include <any>
#include <memory>
#include <typeinfo>
#include <type_traits>
#include <utility>

#include "move_only_function.hpp"

namespace Kros::Utils
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief Similar to std::any, but does not require that the value be copyable.
	*/
	class move_only_any
	{
		template <typename T>
		friend const T& any_cast(const move_only_any& any);

		template <typename T>
		friend T& any_cast(move_only_any& any);

		template <typename T>
		friend T&& any_cast(move_only_any&& any);

		template <typename T>
		friend const T* any_cast(const move_only_any* any);

		template <typename T>
		friend T* any_cast(move_only_any* any);

		public:
			//! \brief Construct an empty move_only_any with no valid stored object.
			move_only_any();
			move_only_any(const move_only_any &obj) = delete;
			move_only_any(move_only_any &obj) = delete;

			/*!
				\brief Move Construct

				This will make obj have no valid stored function object.
			*/
			move_only_any(move_only_any&& obj);

			template <typename T>
			move_only_any(T&& value);

			/*!
				\brief Move Assign

				This will make rhs have no valid stored function object.
			*/
			move_only_any& operator =(move_only_any &&rhs);

			bool has_value() const noexcept;
			const std::type_info& type() const noexcept;

			template <typename T, typename... Args>
			std::decay_t<T>& emplace(Args&&... args);

			void reset() noexcept;
		private:
			using ValuePtr = std::unique_ptr<void, move_only_function<void (void*)>>;

			ValuePtr mValue;
			const std::type_info* mType;
	};

	template <typename T>
	inline const T& any_cast(const move_only_any& any)
	{
		if (auto result = any_cast<T>(&any))
			return *result;
		else
			throw std::bad_any_cast();
	}

	template <typename T>
	inline T& any_cast(move_only_any& any)
	{
		if (auto result = any_cast<T>(&any))
			return *result;
		else
			throw std::bad_any_cast();
	}

	template <typename T>
	inline T&& any_cast(move_only_any&& any)
	{
		if (auto result = any_cast<T>(&any))
			return std::move(*result);
		else
			throw std::bad_any_cast();
	}

	template <typename T>
	inline const T* any_cast(const move_only_any* any)
	{
		if (any and (any->mType == &typeid(T)))
			return static_cast<const T*>(any->mValue.get());
		else
			return nullptr;
	}

	template <typename T>
	inline T* any_cast(move_only_any* any)
	{
		if (any and (any->mType == &typeid(T)))
			return static_cast<T*>(any->mValue.get());
		else
			return nullptr;
	}

	inline move_only_any::move_only_any() :
		mValue(),
		mType(&typeid(void))
	{
	}

	inline move_only_any::move_only_any(move_only_any&& obj) :
		mValue(std::move(obj.mValue)),
		mType(std::exchange(obj.mType, &typeid(void)))
	{
	}

	template <typename T>
	inline move_only_any::move_only_any(T&& value) :
		mValue(ValuePtr(new std::decay_t<T>(std::move(value)), [](void* ptr) { delete (std::decay_t<T>*)ptr; })),
		mType(&typeid(std::decay_t<T>))
	{
	}

	inline move_only_any& move_only_any::operator =(move_only_any&& rhs)
	{
		mValue = std::move(rhs.mValue);
		mType = std::exchange(rhs.mType, &typeid(void));

		return *this;
	}

	inline bool move_only_any::has_value() const noexcept
	{
		return bool(mValue);
	}

	inline const std::type_info& move_only_any::type() const noexcept
	{
		return *mType;
	}

	template <typename T, typename... Args>
	inline std::decay_t<T>& move_only_any::emplace(Args&&... args)
	{
		auto value = new T(std::forward<Args>(args)...);
		mValue = ValuePtr(value, [](void* ptr) { delete (T*)ptr; });
		mType = &typeid(T);

		return *value;
	}

	inline void move_only_any::reset() noexcept
	{
		mValue = ValuePtr();
		mType = &typeid(void);
	}
}

#endif
