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
				Array					= MONO_TYPE_ARRAY,
				GenericInstance			= MONO_TYPE_GENERICINST,
				TypedReference			= MONO_TYPE_TYPEDBYREF,		//< struct System.TypedReference
				
				IntPtr					= MONO_TYPE_I,
				UIntPtr					= MONO_TYPE_U,
				
				FunctionPointer			= MONO_TYPE_FNPTR,
				Object					= MONO_TYPE_OBJECT,
				VectorArray				= MONO_TYPE_SZARRAY,
				
				GenericMethodParameter	= MONO_TYPE_MVAR,
				RequiredCustomModifier	= MONO_TYPE_CMOD_REQD,
				OptionalCustomModifier	= MONO_TYPE_CMOD_OPT,
				Internal				= MONO_TYPE_INTERNAL,
				
				Sentinel				= MONO_TYPE_SENTINEL,
				Pinned					= MONO_TYPE_PINNED,
				
				Enum					= MONO_TYPE_ENUM,
			};
			
			Type(MonoType* internal);
			
			explicit operator Class() const;
			
			std::string GetFullName() const;
			Kind GetKind() const;
			Class GetClass() const;
			
			bool GetIsValueType() const;
			bool GetIsObjectReferenceType() const;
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
	
	inline Type::operator Class() const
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
	
	std::string Type::GetFullName() const
	{
		return mono_type_full_name(mInternal);
	}
	
	Type::Kind Type::GetKind() const
	{
		return Kind(mono_type_get_type(mInternal));
	}
	
	Class Type::GetClass() const
	{
		return mono_class_from_mono_type(mInternal);
	}
	
	bool Type::GetIsValueType() const
	{
		switch (GetKind())
		{
			case Kind::Void:
			case Kind::Bool:
			case Kind::Char:
			case Kind::Int8:
			case Kind::Int16:
			case Kind::Int32:
			case Kind::Int64:
			case Kind::UInt8:
			case Kind::UInt16:
			case Kind::UInt32:
			case Kind::UInt64:
			case Kind::Float32:
			case Kind::Float64:
			case Kind::ValueType:
			case Kind::TypedReference:
			case Kind::IntPtr:
			case Kind::UIntPtr:
			case Kind::Enum:
				return true;
			case Kind::Pointer:
			case Kind::Ref:
			case Kind::Class:
			case Kind::GenericTypeParameter:
			case Kind::Array:
			case Kind::FunctionPointer:
			case Kind::Object:
			case Kind::VectorArray:
			case Kind::GenericMethodParameter:
			case Kind::RequiredCustomModifier:
			case Kind::OptionalCustomModifier:
			case Kind::Internal:
			case Kind::Sentinel:
			case Kind::Pinned:
				return false;
			case Kind::GenericInstance:
				return mono_type_generic_inst_is_valuetype(mInternal);
			default:
				return false;
		}
	}
	
	bool Type::GetIsObjectReferenceType() const
	{
		return mono_type_is_reference(mInternal);
	}
}

#endif
