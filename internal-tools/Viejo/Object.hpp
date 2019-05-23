#ifndef Viejo_Object_hpp
#define Viejo_Object_hpp

#include <functional>
#include <mono/metadata/object.h>

namespace Mono
{
	class Domain;
	class Class;
	class Field;
	class Method;
	class Object;
	class UnhandledString;
	
	class Object
	{
		public:
			// TODO: Allow implicit boxing using Domain::GetCurrent()
			Object(std::nullptr_t internal);
			Object(const UnhandledObject& other);
			Object(MonoObject* internal);
			
			~Object();
			
			template <typename T>
			explicit operator T() const;
			
			MonoObject* GetInternal() const;
			bool GetIsNotNull() const;
			// TODO: Domain GetDomain() const;
			Class GetClass() const;
			Method GetVirtualMethod(Method method) const;
			// TODO: Hash
			// TODO: ToString
			
			template <typename T>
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
			uint32_t mGcHandle;
			
			template <typename Return = UnhandledObject, typename... Args>
			Return InvokeDirect(Method method, Args&&... args) const;
	};
}

#include "Domain.hpp"
#include "Class.hpp"
#include "Method.hpp"
#include "Property.hpp"
#include "UnhandledObject.hpp"
#include "ValueObject.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	/*
	inline Object::Object(Object&& other) :
		mGcHandle(std::exchange(other.mGcHandle, 0))
	{
		// `GCHandle.FromIntPtr` implies that 0 is always an invalid GC Handle.
	}
	*/
	
	inline Object::Object(std::nullptr_t internal) :
		mGcHandle(0) // `GCHandle.FromIntPtr` implies that 0 is always an invalid GC Handle.
	{
	}
	
	inline Object::Object(const UnhandledObject& other) :
		Object(other.GetInternal())
	{
	}
	
	inline Object::Object(MonoObject* internal) : // `internal` is on the stack, so it's safe for now.
		mGcHandle(mono_gchandle_new(internal, true)) // TODO: Check if nullptr?
	{
	}
	
	inline Object::~Object()
	{
		if (mGcHandle)
			mono_gchandle_free(mGcHandle);
	}
	
	inline MonoObject* Object::GetInternal() const
	{
		return mono_gchandle_get_target(mGcHandle);
	}
	
	inline bool Object::GetIsNotNull() const
	{
		return (mGcHandle != 0);
	}
	
	// The following function are OK to use UnhandledObject since it will remain on the stack.
	
	template <typename T>
	inline Object::operator T() const
	{
		return T(UnhandledObject(GetInternal()));
	}
	
	inline Class Object::GetClass() const
	{
		return UnhandledObject(GetInternal()).GetClass();
	}
	
	inline Method Object::GetVirtualMethod(Method method) const
	{
		return UnhandledObject(GetInternal()).GetVirtualMethod(method.GetInternal());
	}
	
	template <typename T>
	inline T Object::GetFieldValue(Field field) const
	{
		return UnhandledObject(GetInternal()).GetFieldValue<T>(field);
	}
	
	template <typename T>
	inline void Object::SetFieldValue(Field field, T value) const
	{
		UnhandledObject(GetInternal()).SetFieldValue<T>(field, value);
	}
	
	template <typename T, typename... Args>
	T Object::GetPropertyValue(Property property, Args&&... args) const
	{
		return UnhandledObject(GetInternal()).GetPropertyValue<T>(property, std::forward<Args>(args)...);
	}
	
	template <typename T, typename... Args>
	void Object::SetPropertyValue(Property property, Args&&... args, T&& value) const
	{
		return UnhandledObject(GetInternal()).SetPropertyValue(property, std::forward<Args>(args)..., std::forward<T>(value));
	}
	
	template <typename Return, typename... Args>
	inline Return Object::Invoke(Method method, Args&&... args) const
	{
		return UnhandledObject(GetInternal()).Invoke<Return>(method, std::forward<Args>(args)...);
	}
	
	template <typename Return, typename... Args>
	inline Return Object::InvokeDirect(Method method, Args&&... args) const
	{
		return UnhandledObject(GetInternal()).InvokeDirect<Return>(method, std::forward<Args>(args)...);
	}
	
	inline UnhandledString Object::ToString() const
	{
		return UnhandledObject(GetInternal()).ToString();
	}
}

#endif
