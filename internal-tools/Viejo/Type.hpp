#ifndef Viejo_Type_hpp
#define Viejo_Type_hpp

#include <mono/metadata/debug-helpers.h>
#include <mono/metadata/metadata.h>

namespace Mono
{
	class Class;
	
	/*
		NOTE: In Mono's API, private context-dependant flags (e.g. parameter IsOut) is stored in the type. This does not reflect what the CLI documentation says. This means that direct type comparisons are broken.
	*/
	class Type
	{
		public:
			enum class Kind
			{
				Void	= MONO_TYPE_VOID,
				Bool	= MONO_TYPE_BOOLEAN,
				Char	= MONO_TYPE_CHAR,
				Int8	= MONO_TYPE_I1,
				Int16	= MONO_TYPE_I2,
				Int32	= MONO_TYPE_I4,
				Int64	= MONO_TYPE_I8,
				UInt8	= MONO_TYPE_U1,
				UInt16	= MONO_TYPE_U2,
				UInt32	= MONO_TYPE_U4,
				UInt64	= MONO_TYPE_U8,
				Float32	= MONO_TYPE_R4,
				Float64	= MONO_TYPE_R8,
				String	= MONO_TYPE_STRING,
				
				Pointer					= MONO_TYPE_PTR,
				Ref						= MONO_TYPE_BYREF,
				ValueType				= MONO_TYPE_VALUETYPE,
				Class					= MONO_TYPE_CLASS,
				GenericTypeParameter	= MONO_TYPE_VAR,
				// TODO: Array vs SzArray?
				GenericInstance			= MONO_TYPE_GENERICINST,
				// TODO: TypedByRef?
				
				IntPtr					= MONO_TYPE_I,
				UIntPtr					= MONO_TYPE_U,
				
				FunctionPointer			= MONO_TYPE_FNPTR,
				Object					= MONO_TYPE_OBJECT,
				// TODO: Array vs SzArray?
				
				GenericMethodParameter	= MONO_TYPE_MVAR,
				RequiredCustomModifier	= MONO_TYPE_CMOD_REQD,
				OptionalCustomModifier	= MONO_TYPE_CMOD_OPT,
				Internal				= MONO_TYPE_INTERNAL,
				
				Sentinel				= MONO_TYPE_SENTINEL,
				Pinned					= MONO_TYPE_PINNED,
				
				Enum					= MONO_TYPE_ENUM,
			};
			
			Type(MonoType* internal);
			
			explicit operator Class();
			
			std::string GetFullName();
			Kind GetKind();
			Class GetClass();
		private:
			MonoType* mInternal;
	};
}

#include "Class.hpp"

namespace Mono
{
	inline Type::Type(MonoType* internal) :
		mInternal(internal)
	{
	}
	
	inline Type::operator Class()
	{
		// TODO: This might be wrong for generic types?
		switch (GetKind())
		{
			case Kind::Class:
			case Kind::ValueType:
				return mono_type_get_class(mInternal);
			default:
				throw std::logic_error("Type is not a class.");
		}
	}
	
	std::string Type::GetFullName()
	{
		return mono_type_full_name(mInternal);
	}
	
	Type::Kind Type::GetKind()
	{
		return Kind(mono_type_get_type(mInternal));
	}
	
	Class Type::GetClass()
	{
		return mono_class_from_mono_type(mInternal);
	}
}

#endif
