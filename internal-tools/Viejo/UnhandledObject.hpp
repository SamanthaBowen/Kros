/*
	Viejo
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

#ifndef Viejo_UnhandledObject_hpp
#define Viejo_UnhandledObject_hpp

#include <functional>
#include <mono/metadata/object.h>

namespace Mono
{
	class Domain;
	class Class;
	class Field;
	class Method;
	class Property;
	class GcHandle;
	class Object;
	class UnhandledArray;
	class UnhandledString;
	class UnhandledValueObject;
	class ValueObject;
	
	template <typename ValueObjectHandler>
	std::invoke_result_t<ValueObjectHandler, UnhandledValueObject&> CreateAndUseValueObject(Class class_, ValueObjectHandler&& handler);
	
	namespace detail
	{
		template <typename T>
		struct Unboxer;
		
		template <typename T>
		struct TypeTraits;
	}
	
	/*
		Mono uses conservative scanning for native stacks so it will even detect a raw pointer.
		
		However, if a user of this library ends up storing an raw MonoObject pointer on the heap or another region, Mono could erroneously collect the object. So `Mono::Object` don't directly carry a MonoObject. Instead, its hold a pinned GC Handle.
		
		However, we provide a `Mono::UnhandledObject` that should be safe unless the user attempts to allocate it on the heap. It can not be copied or moved so accidental non-stack variable storage should be avoidable.
	*/
	
	class UnhandledObject
	{
		friend Domain;
		friend Method;
		friend GcHandle;
		friend Object;
		friend UnhandledArray;
		friend UnhandledString;
		friend UnhandledValueObject;
		friend ValueObject;
		
		template <typename ValueObjectHandler>
		friend std::invoke_result_t<ValueObjectHandler, UnhandledValueObject&> Mono::CreateAndUseValueObject(Class class_, ValueObjectHandler&& handler);
		
		template <typename T>
		friend struct detail::Unboxer;
		
		template <typename T>
		friend struct detail::TypeTraits;
		
		public:
			~UnhandledObject();
			
			explicit operator bool() const;
			explicit operator int8_t() const;
			explicit operator int16_t() const;
			explicit operator int32_t() const;
			explicit operator int64_t() const;
			explicit operator uint8_t() const;
			explicit operator uint16_t() const;
			explicit operator uint32_t() const;
			explicit operator uint64_t() const;
			explicit operator float() const;
			explicit operator double() const;
			explicit operator char16_t() const;
			
			explicit operator UnhandledArray() &&;
			explicit operator UnhandledString() &&;
			
			MonoObject* GetInternal() const;
			bool GetIsNotNull() const;
			Domain GetDomain() const;
			Class GetClass() const;
			
			template <typename T>
			T UnboxAndCast() const;
			
			Method GetVirtualMethod(Method method) const;
			
			template <typename T = UnhandledObject>
			T GetFieldValue(Field field) const;
			
			template <typename T>
			void SetFieldValue(Field field, T value) const;
			
			template <typename T = UnhandledObject, typename... Args>
			T GetPropertyValue(Property property, Args&&... args) const;
			
			template <typename T, typename... Args>
			void SetPropertyValue(Property property, Args&&... args, T&& value) const;
			
			template <typename Return = UnhandledObject, typename... Args>
			Return Invoke(Method method, Args&&... args) const;
			
			UnhandledString ToString() const;
		private:
			MonoObject* mInternal;
			
			UnhandledObject(const UnhandledObject& other);
			UnhandledObject(UnhandledObject&& other);
			UnhandledObject(MonoObject* internal);
			
			explicit operator const UnhandledValueObject() const;
			
			template <typename Return = UnhandledObject, typename... Args>
			Return InvokeDirect(Method method, Args&&... args) const;
			
			template <typename T>
			T UnboxUnchecked() const;
	};
}

#include "Domain.hpp"
#include "Class.hpp"
#include "Method.hpp"
#include "Property.hpp"
#include "UnhandledArray.hpp"
#include "UnhandledString.hpp"
#include "detail/Unboxer.hpp"
#include "detail/TypeTraits.hpp"

namespace Mono
{
	inline UnhandledObject::UnhandledObject(const UnhandledObject& other) :
		mInternal(other.mInternal)
	{
	}
	
	inline UnhandledObject::UnhandledObject(UnhandledObject&& other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline UnhandledObject::UnhandledObject(MonoObject* internal) :
		mInternal(std::exchange(internal, nullptr)) // Erase the argument so the conservative scanner can collect.
	{
	}
	
	inline UnhandledObject::~UnhandledObject()
	{
		// Erase the internal pointer so the conservative scanner can collect.
		mInternal = nullptr;
	}
	
	template <typename T>
	inline T UnhandledObject::UnboxAndCast() const
	{
		return detail::Unboxer<T>::UnboxAndCast(*this);
	}
	
	template <typename T>
	inline T UnhandledObject::UnboxUnchecked() const
	{
		return *(const T *)(mono_object_unbox(mInternal));
	}
	
	inline UnhandledObject::operator bool() const
	{
		return UnboxAndCast<bool>();
	}
	
	inline UnhandledObject::operator int8_t() const
	{
		return UnboxAndCast<int8_t>();
	}
	
	inline UnhandledObject::operator int16_t() const
	{
		return UnboxAndCast<int16_t>();
	}
	
	inline UnhandledObject::operator int32_t() const
	{
		return UnboxAndCast<int32_t>();
	}
	
	inline UnhandledObject::operator int64_t() const
	{
		return UnboxAndCast<int64_t>();
	}
	
	inline UnhandledObject::operator uint8_t() const
	{
		return UnboxAndCast<uint8_t>();
	}
	
	inline UnhandledObject::operator uint16_t() const
	{
		return UnboxAndCast<uint16_t>();
	}
	
	inline UnhandledObject::operator uint32_t() const
	{
		return UnboxAndCast<uint32_t>();
	}
	
	inline UnhandledObject::operator uint64_t() const
	{
		return UnboxAndCast<uint64_t>();
	}
	
	inline UnhandledObject::operator char16_t() const
	{
		return UnboxAndCast<char16_t>();
	}
	
	inline UnhandledObject::operator UnhandledArray() &&
	{
		return UnhandledArray((MonoArray*)(std::exchange(mInternal, nullptr)));
	}
	
	inline UnhandledObject::operator UnhandledString() &&
	{
		return UnhandledString((MonoString*)(std::exchange(mInternal, nullptr)));
	}
	
	inline UnhandledObject::operator const UnhandledValueObject() const
	{
		if (!GetClass().GetIsValueType())
			throw std::bad_cast();
		
		return UnhandledValueObject(GetClass(), mono_object_unbox(mInternal));
	}
	
	inline MonoObject* UnhandledObject::GetInternal() const
	{
		return mInternal;
	}
	
	inline bool UnhandledObject::GetIsNotNull() const
	{
		return (mInternal != nullptr);
	}
	
	inline Domain UnhandledObject::GetDomain() const
	{
		return mono_object_get_domain(mInternal);
	}
	
	inline Class UnhandledObject::GetClass() const
	{
		return mono_object_get_class(mInternal);
	}
	
	inline Method UnhandledObject::GetVirtualMethod(Method method) const
	{
		return mono_object_get_virtual_method(mInternal, method.GetInternal());
	}
	
	template <typename T>
	inline T UnhandledObject::GetFieldValue(Field field) const
	{
		return detail::TypeTraits<T>::Get
		(
			std::bind
			(
				mono_field_get_value,
				mInternal, field.GetInternal(), std::placeholders::_1
			),
			field.GetType(),
			std::bind
			(
				&UnhandledObject::GetDomain,
				this
			)
		);
	}
	
	template <typename T>
	inline void UnhandledObject::SetFieldValue(Field field, T value) const
	{
		detail::TypeTraits<T>::Set
		(
			std::bind
			(
				mono_field_set_value,
				mInternal, field.GetInternal(), std::placeholders::_1
			),
			field.GetType(),
			std::bind
			(
				&UnhandledObject::GetDomain,
				this
			)
		);
	}
	
	template <typename T, typename... Args>
	T UnhandledObject::GetPropertyValue(Property property, Args&&... args) const
	{
		return Invoke<T>(property.GetGetMethod(), std::forward<Args>(args)...);
	}
	
	template <typename T, typename... Args>
	void UnhandledObject::SetPropertyValue(Property property, Args&&... args, T&& value) const
	{
		Invoke<void>(property.GetSetMethod(), std::forward<Args>(args)..., std::forward<T>(value));
	}
	
	template <typename Return, typename... Args>
	inline Return UnhandledObject::Invoke(Method method, Args&&... args) const
	{
		return InvokeDirect<Return>(GetVirtualMethod(method), std::forward<Args>(args)...);
	}
	
	template <typename Return, typename... Args>
	inline Return UnhandledObject::InvokeDirect(Method method, Args&&... args) const
	{
		if (method.GetSignature().GetIsInstanceMethod())
			return method.InvokeDirect<Return>(*this, std::forward<Args>(args)...);
		else
			return method.InvokeDirect<Return>(std::forward<Args>(args)...);
	}
	
	inline UnhandledString UnhandledObject::ToString() const
	{
		// TODO: Support exceptions.
		return mono_object_to_string(mInternal, nullptr);
	}
}

#endif
