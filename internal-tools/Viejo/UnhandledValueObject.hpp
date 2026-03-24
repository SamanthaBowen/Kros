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

#ifndef Viejo_UnhandledValueObject_hpp
#define Viejo_UnhandledValueObject_hpp

namespace Mono
{
	class Class;
	class UnhandledObject;
	class UnhandledValueObject;
	class ValueObject;
	
	namespace detail
	{
		template <typename T>
		struct Unboxer;
		
		template <typename T>
		struct TypeTraits;
	}
	
	template <typename ValueObjectHandler>
	std::invoke_result_t<ValueObjectHandler, UnhandledValueObject&> CreateAndUseValueObject(Class class_, ValueObjectHandler&& handler);
	
	class UnhandledValueObject
	{
		friend UnhandledObject;
		friend ValueObject;
		
		template <typename T>
		friend struct detail::Unboxer;
		
		template <typename T>
		friend struct detail::TypeTraits;
		
		template <typename ValueObjectHandler>
		friend std::invoke_result_t<ValueObjectHandler, UnhandledValueObject&> Mono::CreateAndUseValueObject(Class class_, ValueObjectHandler&& handler);
		
		public:
			operator UnhandledObject() const;
			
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
			
			UnhandledValueObject& operator=(const UnhandledValueObject &rhs);
			UnhandledValueObject& operator=(const UnhandledObject &rhs);
			void Clear();
			
			Class GetClass() const;
			void* GetData();
			const void* GetData() const;
			
			template <typename T>
			T GetAndCast() const;
			
			// TODO: Method GetVirtualMethod(Method method) const;
			// TODO: Hash and ToString (not const?)
			
			template <typename T = UnhandledObject>
			T GetFieldValue(Field field) const;
			
			template <typename T>
			void SetFieldValue(Field field, T value);
			
			// TODO: template <typename Return = UnhandledObject, typename... Args> Return Invoke(Method method, Args&&... args);
		private:
			Class mClass;
			std::byte* mData;
			
			UnhandledValueObject(const UnhandledValueObject& other) = delete;
			UnhandledValueObject(UnhandledValueObject&& other) = delete;
			
			UnhandledValueObject(Class class_, void* data);
			
			template <typename T>
			T UnboxUnchecked() const;
			
			// TODO: template <typename Return = UnhandledObject, typename... Args> Return InvokeDirect(Method method, Args&&... args);
	};
}

#include <memory>

#include "Domain.hpp"
#include "Class.hpp"
#include "Method.hpp"
#include "UnhandledObject.hpp"

#include "detail/Unboxer.hpp"
#include "detail/TypeTraits.hpp"

namespace Mono
{
	template <typename ValueObjectHandler>
	std::invoke_result_t<ValueObjectHandler, UnhandledValueObject&> CreateAndUseValueObject(Class class_, ValueObjectHandler&& handler)
	{
		const auto allocInfo = class_.GetValueAllocationInfo();
		const size_t aligningSize = allocInfo.Size + (allocInfo.Alignment - 1);
		
		// NOTE: `alloca` is nasty, but to avoid object fields getting GCed, UnhandledValueObject's data has to be on the stack. `alloca` allocated data is freed automatically.
		void *const allocatedData = alloca(aligningSize);
		void* data = allocatedData;
		
		{
			size_t space = aligningSize;
			std::align(allocInfo.Alignment, allocInfo.Size, data, space);
		}
		
		UnhandledValueObject obj(class_, data);
		obj.Clear();
		const auto result = handler((UnhandledValueObject &)(obj));
		obj.Clear();
		return result;
	}
	
	inline UnhandledValueObject::UnhandledValueObject(Class class_, void* data) :
		mClass(class_),
		mData((std::byte*)(data))
	{
	}
	
	inline UnhandledValueObject& UnhandledValueObject::operator =(const UnhandledValueObject &rhs)
	{
		mono_value_copy(mData, const_cast<void*>(rhs.GetData()), mClass);
		return *this;
	}
	
	inline UnhandledValueObject& UnhandledValueObject::operator =(const UnhandledObject &rhs)
	{
		mono_value_copy(mData, mono_object_unbox(rhs.GetInternal()), mClass);
		return *this;
	}
	
	inline void UnhandledValueObject::Clear()
	{
		std::fill(mData, mData + GetClass().GetValueAllocationInfo().Size, std::byte(0));
	}
	
	template <typename T>
	inline T UnhandledValueObject::GetAndCast() const
	{
		return detail::Unboxer<T>::UnboxAndCast(*this);
	}
	
	template <typename T>
	inline T UnhandledValueObject::UnboxUnchecked() const
	{
		return *(const T *)(mData);
	}
	
	inline UnhandledValueObject::operator UnhandledObject() const
	{
		return Domain::GetCurrent().Box(*this);
	}
	
	inline UnhandledValueObject::operator bool() const		{ return GetAndCast<bool>(); }
	inline UnhandledValueObject::operator int8_t() const		{ return GetAndCast<int8_t>(); }
	inline UnhandledValueObject::operator int16_t() const	{ return GetAndCast<int16_t>(); }
	inline UnhandledValueObject::operator int32_t() const	{ return GetAndCast<int32_t>(); }
	inline UnhandledValueObject::operator int64_t() const	{ return GetAndCast<int64_t>(); }
	inline UnhandledValueObject::operator uint8_t() const	{ return GetAndCast<uint8_t>(); }
	inline UnhandledValueObject::operator uint16_t() const	{ return GetAndCast<uint16_t>(); }
	inline UnhandledValueObject::operator uint32_t() const	{ return GetAndCast<uint32_t>(); }
	inline UnhandledValueObject::operator uint64_t() const	{ return GetAndCast<uint64_t>(); }
	inline UnhandledValueObject::operator float() const		{ return GetAndCast<float>(); }
	inline UnhandledValueObject::operator double() const		{ return GetAndCast<double>(); }
	inline UnhandledValueObject::operator char16_t() const	{ return GetAndCast<char16_t>(); }
	
	inline Class UnhandledValueObject::GetClass() const
	{
		return mClass;
	}
	
	inline void* UnhandledValueObject::GetData()
	{
		return mData;
	}
	
	inline const void* UnhandledValueObject::GetData() const
	{
		return mData;
	}
	
	template <typename T>
	inline T UnhandledValueObject::GetFieldValue(Field field) const
	{
		const void* fieldData = mData + field.GetOffset();
		
		return detail::TypeTraits<T>::Get(fieldData, field.GetType(), Domain::GetCurrent);
	}
	
	template <typename T>
	inline void UnhandledValueObject::SetFieldValue(Field field, T value)
	{
		void* fieldData = mData + field.GetOffset();
		
		return detail::TypeTraits<T>::Set(fieldData, value, field.GetType(), Domain::GetCurrent);
	}
}

#endif
