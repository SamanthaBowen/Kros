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

#ifndef Viejo_Object_hpp
#define Viejo_Object_hpp

#include <functional>
#include <mono/metadata/object.h>

#include "GcHandle.hpp"

namespace Mono
{
	class Domain;
	class Class;
	class Field;
	class Method;
	class GcHandle;
	class Object;
	class UnhandledString;
	
	class Object
	{
		public:
			// TODO: Explicit copy+move constructors+assignments.
			
			// TODO: Allow implicit boxing using Domain::GetCurrent()
			Object(std::nullptr_t internal);
			Object(const UnhandledObject& other);
			Object(MonoObject* internal);
			
			operator UnhandledObject() const;
			
			template <typename T>
			explicit operator T() const;
			
			MonoObject* GetInternal() const;
			bool GetIsNotNull() const;
			// TODO: Domain GetDomain() const;
			Class GetClass() const;
			Method GetVirtualMethod(Method method) const;
			// TODO: Hash
			UnhandledString ToString() const;
			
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
		private:
			GcHandle mGcHandle;
			
			template <typename Return = UnhandledObject, typename... Args>
			Return InvokeDirect(Method method, Args&&... args) const;
	};
}

#include "Domain.hpp"
#include "Class.hpp"
#include "Method.hpp"
#include "Property.hpp"
#include "UnhandledObject.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	/*
	inline Object::Object(Object&& other) :
		mGcHandle(std::exchange(other.mGcHandle, nullptr))
	{
		// `GCHandle.FromIntPtr` implies that 0 is always an invalid GC Handle.
	}
	*/
	
	inline Object::Object(std::nullptr_t internal) :
		mGcHandle(internal)
	{
	}
	
	inline Object::Object(const UnhandledObject& other) :
		Object(other.GetInternal())
	{
	}
	
	inline Object::Object(MonoObject* internal) :
		mGcHandle(internal, true)
	{
	}
	
	inline MonoObject* Object::GetInternal() const
	{
		return mGcHandle.Get().GetInternal();
	}
	
	inline bool Object::GetIsNotNull() const
	{
		return (mGcHandle != nullptr);
	}
	
	// The following function are OK to use UnhandledObject since it will remain on the stack.
	
	inline Object::operator UnhandledObject() const
	{
		return mGcHandle.Get();
	}
	
	template <typename T>
	inline Object::operator T() const
	{
		return T(mGcHandle.Get());
	}
	
	inline Class Object::GetClass() const
	{
		return mGcHandle.Get().GetClass();
	}
	
	inline Method Object::GetVirtualMethod(Method method) const
	{
		return mGcHandle.Get().GetVirtualMethod(method.GetInternal());
	}
	
	inline UnhandledString Object::ToString() const
	{
		return mGcHandle.Get().ToString();
	}
	
	template <typename T>
	inline T Object::GetFieldValue(Field field) const
	{
		return mGcHandle.Get().GetFieldValue<T>(field);
	}
	
	template <typename T>
	inline void Object::SetFieldValue(Field field, T value) const
	{
		mGcHandle.Get().SetFieldValue<T>(field, value);
	}
	
	template <typename T, typename... Args>
	T Object::GetPropertyValue(Property property, Args&&... args) const
	{
		return mGcHandle.Get().GetPropertyValue<T>(property, std::forward<Args>(args)...);
	}
	
	template <typename T, typename... Args>
	void Object::SetPropertyValue(Property property, Args&&... args, T&& value) const
	{
		return mGcHandle.Get().SetPropertyValue(property, std::forward<Args>(args)..., std::forward<T>(value));
	}
	
	template <typename Return, typename... Args>
	inline Return Object::Invoke(Method method, Args&&... args) const
	{
		return mGcHandle.Get().Invoke<Return>(method, std::forward<Args>(args)...);
	}
	
	template <typename Return, typename... Args>
	inline Return Object::InvokeDirect(Method method, Args&&... args) const
	{
		return mGcHandle.Get().InvokeDirect<Return>(method, std::forward<Args>(args)...);
	}
}

#endif
