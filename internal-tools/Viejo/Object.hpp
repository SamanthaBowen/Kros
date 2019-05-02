#ifndef Viejo_Object_hpp
#define Viejo_Object_hpp

#include <mono/metadata/object.h>

namespace Mono
{
	class Domain;
	class Class;
	class Method;
	class Object;
	
	/*
		Mono uses conservative scanning for native stacks so it will even detect a raw pointer.
		
		However, if a user of this library ends up storing an raw MonoObject pointer on the heap or another region, Mono could erroneously collect the object. So `Mono::Object` don't directly carry a MonoObject. Instead, its hold a pinned GC Handle.
		
		However, we provide a `Mono::UnhandledObject` that should be safe unless the user attempts to allocate it on the heap. It can not be copied or moved so accidental non-stack variable storage should be avoidable.
	*/
	
	class UnhandledObject
	{
		friend Domain;
		friend Method;
		friend Object;
		
		public:
			UnhandledObject(const UnhandledObject& other) = delete;
			UnhandledObject(UnhandledObject&& other) = delete;
			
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
			
			MonoObject* GetInternal() const;
			Class GetClass() const;
			Method GetVirtualMethod(Method method) const;
		private:
			MonoObject* mInternal;
			
			UnhandledObject(MonoObject* internal);
			
			template <typename T>
			T Unbox() const;
	};
	
	class Object
	{
		public:
			Object(Object&& other);
			Object(const UnhandledObject& other);
			Object(MonoObject* internal);
			
			~Object();
			
			template <typename T>
			explicit operator T() const;
			
			MonoObject* GetInternal() const;
			
			// TODO: Domain GetDomain() const;
			Class GetClass() const;
			Method GetVirtualMethod(Method method) const;
			// TODO: Hash
			// TODO: ToString
		private:
			uint32_t mGcHandle;
	};
}

#include "Domain.hpp"
#include "Class.hpp"
#include "Method.hpp"

namespace Mono
{
	inline UnhandledObject::UnhandledObject(MonoObject* internal) :
		mInternal(internal)
	{
	}
	
	inline UnhandledObject::~UnhandledObject()
	{
		// Erase the internal pointer so the conservative scanner can collect.
		mInternal = nullptr;
	}
	
	template <typename T>
	inline T UnhandledObject::Unbox() const
	{
		return *(const T *)(mono_object_unbox(mInternal));
	}
	
	inline UnhandledObject::operator bool() const
	{
		// TODO: bad_unbox_cast/BadUnboxCast/bad_unbox/BadUnbox exception type
		
		if (GetClass() == GetBooleanClass())
			return Unbox<bool>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator int8_t() const
	{
		if (GetClass() == GetSByteClass())
			return Unbox<int8_t>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator int16_t() const
	{
		const auto class_ = GetClass();
		
		if (class_ == GetSByteClass())
			return Unbox<int8_t>();
		else if (class_ == GetByteClass())
			return Unbox<uint8_t>();
		else if (class_ == GetInt16Class())
			return Unbox<int16_t>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator int32_t() const
	{
		const auto class_ = GetClass();
		
		if (class_ == GetSByteClass())
			return Unbox<int8_t>();
		else if (class_ == GetByteClass())
			return Unbox<uint8_t>();
		else if (class_ == GetInt16Class())
			return Unbox<int16_t>();
		else if (class_ == GetUInt16Class())
			return Unbox<uint16_t>();
		else if (class_ == GetInt32Class())
			return Unbox<int32_t>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator int64_t() const
	{
		const auto class_ = GetClass();
		
		if (class_ == GetSByteClass())
			return Unbox<int8_t>();
		else if (class_ == GetByteClass())
			return Unbox<uint8_t>();
		else if (class_ == GetInt16Class())
			return Unbox<int16_t>();
		else if (class_ == GetUInt16Class())
			return Unbox<uint16_t>();
		else if (class_ == GetInt32Class())
			return Unbox<int32_t>();
		else if (class_ == GetUInt32Class())
			return Unbox<uint32_t>();
		else if (class_ == GetInt64Class())
			return Unbox<int64_t>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator uint8_t() const
	{
		if (GetClass() == GetByteClass())
			return Unbox<uint8_t>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator uint16_t() const
	{
		const auto class_ = GetClass();
		
		if (class_ == GetByteClass())
			return Unbox<uint8_t>();
		else if (class_ == GetUInt16Class())
			return Unbox<uint16_t>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator uint32_t() const
	{
		const auto class_ = GetClass();
		
		if (class_ == GetByteClass())
			return Unbox<uint8_t>();
		else if (class_ == GetUInt16Class())
			return Unbox<uint16_t>();
		else if (class_ == GetUInt32Class())
			return Unbox<uint32_t>();
		else
			throw std::bad_cast();
	}
	
	inline UnhandledObject::operator uint64_t() const
	{
		const auto class_ = GetClass();
		
		if (class_ == GetByteClass())
			return Unbox<uint8_t>();
		else if (class_ == GetUInt16Class())
			return Unbox<uint16_t>();
		else if (class_ == GetUInt32Class())
			return Unbox<uint32_t>();
		else if (class_ == GetUInt64Class())
			return Unbox<uint64_t>();
		else
			throw std::bad_cast();
	}
	
	inline MonoObject* UnhandledObject::GetInternal() const
	{
		return mInternal;
	}
	
	inline Class UnhandledObject::GetClass() const
	{
		return mono_object_get_class(mInternal);
	}
	
	inline Method UnhandledObject::GetVirtualMethod(Method method) const
	{
		return mono_object_get_virtual_method(mInternal, method.GetInternal());
	}
	
	inline Object::Object(Object&& other) :
		mGcHandle(std::exchange(other.mGcHandle, 0))
	{
		// `GCHandle.FromIntPtr` implies that 0 is always an invalid GC Handle.
	}
	
	inline Object::Object(const UnhandledObject& other) :
		Object(other.GetInternal())
	{
	}
	
	inline Object::Object(MonoObject* internal) : // `internal` is on the stack, so it's safe for now.
		mGcHandle(mono_gchandle_new(internal, true))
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
}

#endif
