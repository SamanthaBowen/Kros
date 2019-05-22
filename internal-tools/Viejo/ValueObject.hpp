#ifndef Viejo_ValueObject_hpp
#define Viejo_ValueObject_hpp

namespace Mono
{
	class Class;
	class UnhandledObject;
	class Object;
	
	namespace detail
	{
		template <typename T>
		struct Unboxer;
		
		template <typename T>
		struct TypeTraits;
	}
	
	class ValueObject
	{
		// TODO: It is a huge problem if a ValueObject contains a reference to an Object as it might get GC'ed.
		
		template <typename T>
		friend struct detail::Unboxer;
		
		template <typename T>
		friend struct detail::TypeTraits;
		
		public:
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
			
			Class GetClass() const;
			void* GetData() const;
			
			template <typename T>
			T GetAndCast() const;
			
			// TODO: Method GetVirtualMethod(Method method) const;
			// TODO: Hash and ToString
			
			template <typename T>
			T GetFieldValue(Field field) const;
			
			template <typename T>
			void SetFieldValue(Field field, T value) const;
			
			// TODO: template <typename Return = UnhandledObject, typename... Args> Return Invoke(Method method, Args&&... args) const;
		private:
			Class mClass;
			std::unique_ptr<std::byte[]> mData;
			
			ValueObject(const ValueObject& other);
			ValueObject(ValueObject&& other);
			
			// Default Value Constructor
			ValueObject(Class class_);
			
			// Unboxing Constructors
			ValueObject(const UnhandledObject &obj);
			
			// Boxing Constructors
			// TODO: use Domain::GetCurrent operator UnhandledObject() const;
			// TODO: use Domain::GetCurrent operator Object() const;
			
			size_t AllocateData();
			
			template <typename T>
			T UnboxUnchecked() const;
			
			// TODO: template <typename Return = UnhandledObject, typename... Args> Return InvokeDirect(Method method, Args&&... args) const;
	};
}

#include "Domain.hpp"
#include "Class.hpp"
#include "Method.hpp"
#include "Object.hpp"
#include "detail/Unboxer.hpp"
#include "detail/TypeTraits.hpp"

namespace Mono
{
	inline ValueObject::ValueObject(const ValueObject& other) :
		mClass(other.mClass)
	{
		AllocateData();
		mono_value_copy(mData.get(), other.mData.get(), mClass.GetInternal());
	}
	
	inline ValueObject::ValueObject(ValueObject&& other) :
		mClass(std::exchange(other.mClass, GetVoidClass()))
	{
		AllocateData();
	}
	
	inline ValueObject::ValueObject(const UnhandledObject &obj) :
		mClass(obj.GetClass())
	{
		AllocateData();
		mono_value_copy(mData.get(), mono_object_unbox(obj.GetInternal()), mClass.GetInternal());
	}
	
	inline ValueObject::ValueObject(Class class_) :
		mClass(class_)
	{
		size_t size = AllocateData();
		
		std::fill(mData.get(), mData.get() + size, std::byte(0));
	}
	
	inline size_t ValueObject::AllocateData()
	{
		uint32_t size;
		uint32_t align;
		size = mono_class_value_size(mClass.GetInternal(), &align);
		
		mData = std::unique_ptr<std::byte[]>((std::byte*)(aligned_alloc(align, size)));
		return size;
	}
	
	template <typename T>
	inline T ValueObject::GetAndCast() const
	{
		return detail::Unboxer<T>::UnboxAndCast(*this);
	}
	
	template <typename T>
	inline T ValueObject::UnboxUnchecked() const
	{
		return *(const T *)(mData.get());
	}
	
	inline ValueObject::operator bool() const		{ return GetAndCast<bool>(); }
	inline ValueObject::operator int8_t() const		{ return GetAndCast<int8_t>(); }
	inline ValueObject::operator int16_t() const	{ return GetAndCast<int16_t>(); }
	inline ValueObject::operator int32_t() const	{ return GetAndCast<int32_t>(); }
	inline ValueObject::operator int64_t() const	{ return GetAndCast<int64_t>(); }
	inline ValueObject::operator uint8_t() const	{ return GetAndCast<uint8_t>(); }
	inline ValueObject::operator uint16_t() const	{ return GetAndCast<uint16_t>(); }
	inline ValueObject::operator uint32_t() const	{ return GetAndCast<uint32_t>(); }
	inline ValueObject::operator uint64_t() const	{ return GetAndCast<uint64_t>(); }
	inline ValueObject::operator float() const		{ return GetAndCast<float>(); }
	inline ValueObject::operator double() const		{ return GetAndCast<double>(); }
	inline ValueObject::operator char16_t() const	{ return GetAndCast<char16_t>(); }
	
	inline Class ValueObject::GetClass() const
	{
		return mClass;
	}
	
	inline void* ValueObject::GetData() const
	{
		return mData.get();
	}
	
	template <typename T>
	inline T ValueObject::GetFieldValue(Field field) const
	{
		// TODO: Cast?
		// TODO: Get uint32_t mono_field_get_offset(MonoClassField* field)
	}
	
	template <typename T>
	inline void ValueObject::SetFieldValue(Field field, T value) const
	{
		// TODO: Cast?
	}
}

#endif
