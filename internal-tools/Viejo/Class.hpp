#ifndef Viejo_Class_hpp
#define Viejo_Class_hpp

#include <mono/metadata/class.h>
#include "detail/Iterator.hpp"

namespace Mono
{
	class Image;
	class Field;
	class Method;
	class Property;
	class Type;
	
	class Class
	{
		public:
			using InternalType = MonoClass;
			
			using Fields =
				detail::Iterable
				<
					Class,
					Field,
					mono_class_num_fields,
					mono_class_get_fields
				>;
			
			using Methods =
				detail::Iterable
				<
					Class,
					Method,
					mono_class_num_methods,
					mono_class_get_methods
				>;
				
			using Properties =
				detail::Iterable
				<
					Class,
					Property,
					mono_class_num_properties,
					mono_class_get_properties
				>;
			
			Class(MonoClass* internal);
			
			~Class();
			
			bool operator ==(Class rhs) const;
			bool operator !=(Class rhs) const;
			operator Type() const;
			
			MonoClass* GetInternal() const;
			Image GetImage() const;
			std::string GetName() const;
			
			Class GetElementClass() const;
			
			Fields GetFields() const;
			Properties GetProperties() const;
			
			Methods GetMethods() const;
			Method GetMethod(const std::string &name, int parameterCount = -1) const;
		private:
			MonoClass* mInternal;
	};
	
	Class GetObjectClass();
	Class GetVoidClass();
	Class GetBooleanClass();
	Class GetSByteClass();
	Class GetByteClass();
	Class GetInt16Class();
	Class GetUInt16Class();
	Class GetInt32Class();
	Class GetUInt32Class();
	Class GetInt64Class();
	Class GetUInt64Class();
	Class GetSingleClass();
	Class GetDoubleClass();
	Class GetCharClass();
	// TODO: Other Classes
}

#include "Image.hpp"
#include "Field.hpp"
#include "Method.hpp"
#include "Property.hpp"
#include "Type.hpp"

namespace Mono
{
	/*
	inline Class::Class(Class &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	*/
	
	inline Class::Class(MonoClass* internal) :
		mInternal(internal)
	{
	}
	
	inline Class::~Class()
	{
	}
	
	inline bool Class::operator ==(Class rhs) const
	{
		return mInternal == rhs.mInternal;
	}
	
	inline bool Class::operator !=(Class rhs) const
	{
		return mInternal != rhs.mInternal;
	}
	
	inline Class::operator Type() const
	{
		return mono_class_get_type(mInternal);
	}
	
	inline MonoClass* Class::GetInternal() const
	{
		return mInternal;
	}
	
	inline Image Class::GetImage() const
	{
		return mono_class_get_image(mInternal);
	}
	
	inline std::string Class::GetName() const
	{
		return std::string(mono_class_get_name(mInternal));
	}
	
	inline Class Class::GetElementClass() const
	{
		return mono_class_get_element_class(mInternal);
	}
	
	inline Class::Fields Class::GetFields() const
	{
		return Fields(*this);
	}
	
	inline Class::Methods Class::GetMethods() const
	{
		return Methods(*this);
	}
	
	inline Class::Properties Class::GetProperties() const
	{
		return Properties(*this);
	}
	
	inline Method Class::GetMethod(const std::string &name, int parameterCount) const
	{
		return mono_class_get_method_from_name(mInternal, name.c_str(), parameterCount);
	}
	
	inline Class GetObjectClass()	{ return mono_get_object_class(); }
	inline Class GetVoidClass()		{ return mono_get_void_class(); }
	inline Class GetBooleanClass()	{ return mono_get_boolean_class(); }
	inline Class GetSByteClass()	{ return mono_get_sbyte_class(); }
	inline Class GetByteClass()		{ return mono_get_byte_class(); }
	inline Class GetInt16Class()	{ return mono_get_int16_class(); }
	inline Class GetUInt16Class()	{ return mono_get_uint16_class(); }
	inline Class GetInt32Class()	{ return mono_get_int32_class(); }
	inline Class GetUInt32Class()	{ return mono_get_uint32_class(); }
	inline Class GetInt64Class()	{ return mono_get_int64_class(); }
	inline Class GetUInt64Class()	{ return mono_get_uint64_class(); }
	inline Class GetSingleClass()	{ return mono_get_single_class(); }
	inline Class GetDoubleClass()	{ return mono_get_double_class(); }
	inline Class GetCharClass()		{ return mono_get_char_class(); }
}

#endif
