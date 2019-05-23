#ifndef Viejo_detail_TypeTraits_hpp
#define Viejo_detail_TypeTraits_hpp

#include <type_traits>

#include "Type.hpp"

namespace Mono
{
	class Class;
	class UnhandledObject;
	class Object;
	
	namespace detail
	{
		template <typename T, Type::Kind TypeKind_, Class (*GetClassF)()>
		struct PrimitiveTypeTraits
		{
			static constexpr Type::Kind TypeKind = TypeKind_;
			static constexpr bool IsValueType = true;
			
			static Class GetClass();
			
			template <typename DomainGetter>
			static T Get(const void* ptr, Type type, DomainGetter getDomain);
			
			template <typename DomainGetter>
			static void Set(void* ptr, T value, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static T Get(Taker takeVoidPtr, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static std::invoke_result_t<Taker, void*> Set(Taker takeVoidPtr, T value, Type type, DomainGetter getDomain);
		};
		
		template <typename T>
		struct TypeTraits;
		
		template <typename T> struct TypeTraits<const T &> :	public TypeTraits<T> {};
		template <typename T> struct TypeTraits<T &> :			public TypeTraits<T> {};
		
		template <> struct TypeTraits<bool> :		public PrimitiveTypeTraits<bool,		Type::Kind::Bool,		GetBooleanClass> { };
		template <> struct TypeTraits<char16_t> :	public PrimitiveTypeTraits<char16_t,	Type::Kind::Char,		GetCharClass> { };
		template <> struct TypeTraits<int8_t> :		public PrimitiveTypeTraits<int8_t,		Type::Kind::Int8,		GetSByteClass> { };
		template <> struct TypeTraits<int16_t> :	public PrimitiveTypeTraits<int16_t,		Type::Kind::Int16,		GetInt16Class> { };
		template <> struct TypeTraits<int32_t> :	public PrimitiveTypeTraits<int32_t,		Type::Kind::Int32,		GetInt32Class> { };
		template <> struct TypeTraits<int64_t> :	public PrimitiveTypeTraits<int64_t,		Type::Kind::Int64,		GetInt64Class> { };
		template <> struct TypeTraits<uint8_t> :	public PrimitiveTypeTraits<uint8_t,		Type::Kind::UInt8,		GetByteClass> { };
		template <> struct TypeTraits<uint16_t> :	public PrimitiveTypeTraits<uint16_t,	Type::Kind::UInt16,		GetUInt16Class> { };
		template <> struct TypeTraits<uint32_t> :	public PrimitiveTypeTraits<uint32_t,	Type::Kind::UInt32,		GetUInt32Class> { };
		template <> struct TypeTraits<uint64_t> :	public PrimitiveTypeTraits<uint64_t,	Type::Kind::UInt64,		GetUInt64Class> { };
		template <> struct TypeTraits<float> :		public PrimitiveTypeTraits<float,		Type::Kind::Float32,	GetSingleClass> { };
		template <> struct TypeTraits<double> :		public PrimitiveTypeTraits<double,		Type::Kind::Float64,	GetDoubleClass> { };
		
		template <>
		struct TypeTraits<std::nullptr_t>
		{
			template <typename DomainGetter>
			static std::nullptr_t Get(const void* ptr, Type type, DomainGetter getDomain);
			
			template <typename DomainGetter>
			static void Set(void* ptr, std::nullptr_t value, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static std::nullptr_t Get(Taker takeVoidPtr, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static std::invoke_result_t<Taker, void*> Set(Taker takeVoidPtr, std::nullptr_t value, Type type, DomainGetter getDomain);
		};
		
		template <>
		struct TypeTraits<UnhandledObject>
		{
			template <typename DomainGetter>
			static UnhandledObject Get(const void* ptr, Type type, DomainGetter getDomain);
			
			template <typename DomainGetter>
			static void Set(void* ptr, UnhandledObject value, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static UnhandledObject Get(Taker takeVoidPtr, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static std::invoke_result_t<Taker, void*> Set(Taker takeVoidPtr, UnhandledObject value, Type type, DomainGetter getDomain);
		};
		
		template <>
		struct TypeTraits<Object>
		{
			template <typename DomainGetter>
			static Object Get(const void* ptr, Type type, DomainGetter getDomain);
			
			template <typename DomainGetter>
			static void Set(void* ptr, Object value, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static UnhandledObject Get(Taker takeVoidPtr, Type type, DomainGetter getDomain);
			
			template <typename Taker, typename DomainGetter>
			static std::invoke_result_t<Taker, void*> Set(Taker takeVoidPtr, UnhandledObject value, Type type, DomainGetter getDomain);
		};
	}
}

#include "../Class.hpp"
#include "../Object.hpp"

namespace Mono::detail
{
	template <typename T, Type::Kind TypeKind_, Class (*GetClassF)()>
	inline Class PrimitiveTypeTraits<T, TypeKind_, GetClassF>::GetClass()
	{
		return GetClassF();
	}
	
	template <typename T, Type::Kind TypeKind_, Class (*GetClassF)()>
	template <typename DomainGetter>
	T PrimitiveTypeTraits<T, TypeKind_, GetClassF>::Get(const void* ptr, Type type, DomainGetter getDomain)
	{
		if (type.GetKind() == TypeKind)
			return *(const T *)(ptr);
		else if (type.GetKind() == Type::Kind::Object)
			return TypeTraits<UnhandledObject>::Get(ptr, type, std::forward<DomainGetter>(getDomain)).template UnboxAndCast<T>();
		else
			throw std::bad_cast();
	}
	
	template <typename T, Type::Kind TypeKind_, Class (*GetClassF)()>
	template <typename DomainGetter>
	void PrimitiveTypeTraits<T, TypeKind_, GetClassF>::Set(void* ptr, T value, Type type, DomainGetter getDomain)
	{
		if (type.GetKind() == TypeKind)
			return *(T *)(ptr) = value;
		else if (type.GetKind() == Type::Kind::Object)
			return TypeTraits<UnhandledObject>::Set(ptr, getDomain().Box(value), type, std::forward<DomainGetter>(getDomain));
		else
			throw std::bad_cast();
	}
	
	template <typename T, Type::Kind TypeKind_, Class (*GetClassF)()>
	template <typename Taker, typename DomainGetter>
	inline T PrimitiveTypeTraits<T, TypeKind_, GetClassF>::Get(Taker takeVoidPtr, Type type, DomainGetter getDomain)
	{
		if (type.GetKind() == TypeKind)
		{
			T value;
			takeVoidPtr(&value);
			return value;
		}
		else if (type.GetKind() == Type::Kind::Object)
			return TypeTraits<UnhandledObject>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)).template UnboxAndCast<T>();
		else
			throw std::bad_cast();
	}
	
	template <typename T, Type::Kind TypeKind_, Class (*GetClassF)()>
	template <typename Taker, typename DomainGetter>
	inline std::invoke_result_t<Taker, void*> PrimitiveTypeTraits<T, TypeKind_, GetClassF>::Set(Taker takeVoidPtr, T value, Type type, DomainGetter getDomain)
	{
		if (type.GetKind() == TypeKind)
			return takeVoidPtr(&value);
		else if (type.GetKind() == Type::Kind::Object)
			return TypeTraits<UnhandledObject>::Set(std::forward<Taker>(takeVoidPtr), getDomain().Box(value), type, std::forward<DomainGetter>(getDomain));
		else
			throw std::bad_cast();
	}
	
	template <typename DomainGetter>
	inline std::nullptr_t TypeTraits<std::nullptr_t>::Get(const void* ptr, Type type, DomainGetter getDomain)
	{
		// TODO: Box if needed.
		
		switch (type.GetKind())
		{
			case Type::Kind::Class:
			case Type::Kind::Object:
				// OK
				break;
			default:
				throw std::bad_cast();
		}
		
		void *const value = *(void**)(ptr);
		
		if (value)
			throw std::bad_cast();
		else
			return nullptr;
	}
	
	template <typename DomainGetter>
	inline void TypeTraits<std::nullptr_t>::Set(void* ptr, std::nullptr_t value, Type type, DomainGetter getDomain)
	{
		switch (type.GetKind())
		{
			case Type::Kind::Class:
			case Type::Kind::Object:
				// OK
				break;
			default:
				throw std::bad_cast();
		}
		
		*(void**)(ptr) = value;
	}
	
	template <typename Taker, typename DomainGetter>
	inline std::nullptr_t TypeTraits<std::nullptr_t>::Get(Taker takeVoidPtr, Type type, DomainGetter getDomain)
	{
		// TODO: Box if needed.
		
		switch (type.GetKind())
		{
			case Type::Kind::Class:
			case Type::Kind::Object:
				// OK
				break;
			default:
				throw std::bad_cast();
		}
		
		void* value;
		takeVoidPtr(&value);
		
		if (value)
			throw std::bad_cast();
		else
			return nullptr;
	}
	
	template <typename Taker, typename DomainGetter>
	inline std::invoke_result_t<Taker, void*> TypeTraits<std::nullptr_t>::Set(Taker takeVoidPtr, std::nullptr_t value, Type type, DomainGetter getDomain)
	{
		switch (type.GetKind())
		{
			case Type::Kind::Class:
			case Type::Kind::Object:
				// OK
				break;
			default:
				throw std::bad_cast();
		}
		
		return takeVoidPtr(value);
	}
	
	template <typename DomainGetter>
	inline UnhandledObject TypeTraits<UnhandledObject>::Get(const void* ptr, Type type, DomainGetter getDomain)
	{
		switch (type.GetKind())
		{
			case Type::Kind::Bool:
				return getDomain().Box(TypeTraits<bool>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Char:
				return getDomain().Box(TypeTraits<char16_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int8:
				return getDomain().Box(TypeTraits<int8_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int16:
				return getDomain().Box(TypeTraits<int16_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int32:
				return getDomain().Box(TypeTraits<int32_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int64:
				return getDomain().Box(TypeTraits<int64_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt8:
				return getDomain().Box(TypeTraits<uint8_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt16:
				return getDomain().Box(TypeTraits<uint16_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt32:
				return getDomain().Box(TypeTraits<uint32_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt64:
				return getDomain().Box(TypeTraits<uint64_t>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Float32:
				return getDomain().Box(TypeTraits<float>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Float64:
				return getDomain().Box(TypeTraits<double>::Get(ptr, type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Class:
			case Type::Kind::Object:
			{
				// Ok to store UnhandledObject on stack.
				
				return UnhandledObject(*(MonoObject**)(ptr));
			}
				break;
			default:
				throw std::bad_cast();
		}
	}
	
	template <typename DomainGetter>
	inline void TypeTraits<UnhandledObject>::Set(void* ptr, UnhandledObject value, Type type, DomainGetter getDomain)
	{
		switch (type.GetKind())
		{
			case Type::Kind::Bool:
				return TypeTraits<bool>::Set(ptr, value.UnboxAndCast<bool>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Char:
				return TypeTraits<char16_t>::Set(ptr, value.UnboxAndCast<char16_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int8:
				return TypeTraits<int8_t>::Set(ptr, value.UnboxAndCast<int8_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int16:
				return TypeTraits<int16_t>::Set(ptr, value.UnboxAndCast<int16_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int32:
				return TypeTraits<int32_t>::Set(ptr, value.UnboxAndCast<int32_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int64:
				return TypeTraits<int64_t>::Set(ptr, value.UnboxAndCast<int64_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt8:
				return TypeTraits<uint8_t>::Set(ptr, value.UnboxAndCast<uint8_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt16:
				return TypeTraits<uint16_t>::Set(ptr, value.UnboxAndCast<uint16_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt32:
				return TypeTraits<uint32_t>::Set(ptr, value.UnboxAndCast<uint32_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt64:
				return TypeTraits<uint64_t>::Set(ptr, value.UnboxAndCast<uint64_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Float32:
				return TypeTraits<float>::Set(ptr, value.UnboxAndCast<float>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Float64:
				return TypeTraits<double>::Set(ptr, value.UnboxAndCast<double>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Class:
			case Type::Kind::Object:
				*(MonoObject**)ptr = value.mInternal;
				break;
			default:
				throw std::bad_cast();
		}
	}
	
	template <typename Taker, typename DomainGetter>
	inline UnhandledObject TypeTraits<UnhandledObject>::Get(Taker takeVoidPtr, Type type, DomainGetter getDomain)
	{
		switch (type.GetKind())
		{
			case Type::Kind::Bool:
				return getDomain().Box(TypeTraits<bool>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Char:
				return getDomain().Box(TypeTraits<char16_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int8:
				return getDomain().Box(TypeTraits<int8_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int16:
				return getDomain().Box(TypeTraits<int16_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int32:
				return getDomain().Box(TypeTraits<int32_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Int64:
				return getDomain().Box(TypeTraits<int64_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt8:
				return getDomain().Box(TypeTraits<uint8_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt16:
				return getDomain().Box(TypeTraits<uint16_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt32:
				return getDomain().Box(TypeTraits<uint32_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::UInt64:
				return getDomain().Box(TypeTraits<uint64_t>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Float32:
				return getDomain().Box(TypeTraits<float>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Float64:
				return getDomain().Box(TypeTraits<double>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain)));
				break;
			case Type::Kind::Class:
			case Type::Kind::Object:
			{
				// Ok to store UnhandledObject on stack.
				
				UnhandledObject value(nullptr);
				takeVoidPtr(&value.mInternal);
				return value;
			}
				break;
			default:
				throw std::bad_cast();
		}
	}
	
	template <typename Taker, typename DomainGetter>
	inline std::invoke_result_t<Taker, void*> TypeTraits<UnhandledObject>::Set(Taker takeVoidPtr, UnhandledObject value, Type type, DomainGetter getDomain)
	{
		switch (type.GetKind())
		{
			case Type::Kind::Bool:
				return TypeTraits<bool>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<bool>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Char:
				return TypeTraits<char16_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<char16_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int8:
				return TypeTraits<int8_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<int8_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int16:
				return TypeTraits<int16_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<int16_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int32:
				return TypeTraits<int32_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<int32_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Int64:
				return TypeTraits<int64_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<int64_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt8:
				return TypeTraits<uint8_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<uint8_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt16:
				return TypeTraits<uint16_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<uint16_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt32:
				return TypeTraits<uint32_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<uint32_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::UInt64:
				return TypeTraits<uint64_t>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<uint64_t>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Float32:
				return TypeTraits<float>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<float>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Float64:
				return TypeTraits<double>::Set(std::forward<Taker>(takeVoidPtr), value.UnboxAndCast<double>(), type, std::forward<DomainGetter>(getDomain));
				break;
			case Type::Kind::Class:
			case Type::Kind::Object:
				return takeVoidPtr(value.mInternal);
				break;
			default:
				throw std::bad_cast();
		}
	}
	
	template <typename Taker, typename DomainGetter>
	inline UnhandledObject TypeTraits<Object>::Get(Taker takeVoidPtr, Type type, DomainGetter getDomain)
	{
		return TypeTraits<UnhandledObject>::Get(std::forward<Taker>(takeVoidPtr), type, std::forward<DomainGetter>(getDomain));
	}
	
	template <typename Taker, typename DomainGetter>
	inline std::invoke_result_t<Taker, void*> TypeTraits<Object>::Set(Taker takeVoidPtr, UnhandledObject value, Type type, DomainGetter getDomain)
	{
		return TypeTraits<UnhandledObject>::Set(std::forward<Taker>(takeVoidPtr), std::move(value), type, std::forward<DomainGetter>(getDomain));
	}
}

#endif
