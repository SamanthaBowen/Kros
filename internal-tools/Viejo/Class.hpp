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

#ifndef Viejo_Class_hpp
#define Viejo_Class_hpp

#include <mono/metadata/class.h>

namespace Mono
{
	class Image;
	class Field;
	class Method;
	class Property;
	class Type;
	
	namespace detail
	{
		template
		<
			typename Container,
			typename Element,
			auto GetCount,
			auto GetNext
		>
		class Iterable;
	}
	
	struct ValueAllocationInfo
	{
		uint32_t Size;
		uint32_t Alignment;
		
		constexpr ValueAllocationInfo();
		constexpr ValueAllocationInfo(uint32_t size, uint32_t alignment);
	};
	
	void swap(Class& lhs, Class& rhs);
	
	class Class
	{
		friend void Mono::swap(Class& lhs, Class& rhs);
		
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
			
			operator MonoClass*() const;
			operator Type() const;
			
			bool operator ==(Class rhs) const;
			bool operator !=(Class rhs) const;
			
			MonoClass* GetInternal() const;
			Image GetImage() const;
			std::string GetName() const;
			
			Class GetParent() const;
			bool GetIsValueType() const;
			
			Class GetElementClass() const;
			int32_t GetRank() const;
			
			ValueAllocationInfo GetValueAllocationInfo();
			
			Fields GetFields() const; // TODO: include Parent Fields?
			Field GetField(const std::string& name) const;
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
	Class GetStringClass();
	// TODO: Other Classes
	
	Class GetArrayClass();
	Class GetArrayClass(Class elementClass, uint32_t rank = 1, bool bounded = false);
}

#include "Image.hpp"
#include "Field.hpp"
#include "Method.hpp"
#include "Property.hpp"
#include "Type.hpp"
#include "detail/Iterator.hpp"

namespace Mono
{
	inline constexpr ValueAllocationInfo::ValueAllocationInfo() :
		Size(),
		Alignment()
	{
	}
	
	inline constexpr ValueAllocationInfo::ValueAllocationInfo(uint32_t size, uint32_t alignment) :
		Size(size),
		Alignment(alignment)
	{
	}
	
	inline void swap(Class& lhs, Class& rhs)
	{
		std::swap(lhs.mInternal, rhs.mInternal);
	}
	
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
	
	inline Class::operator MonoClass*() const
	{
		return GetInternal();
	}
	
	inline Class::operator Type() const
	{
		return mono_class_get_type(mInternal);
	}
	
	inline bool Class::operator ==(Class rhs) const
	{
		return mInternal == rhs.mInternal;
	}
	
	inline bool Class::operator !=(Class rhs) const
	{
		return mInternal != rhs.mInternal;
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
	
	inline Class Class::GetParent() const
	{
		return mono_class_get_parent(mInternal);
	}
	
	bool Class::GetIsValueType() const
	{
		return Type(*this).GetIsValueType();
	}
	
	inline Class Class::GetElementClass() const
	{
		return mono_class_get_element_class(mInternal);
	}
	
	inline int32_t Class::GetRank() const
	{
		return mono_class_get_rank(mInternal);
	}
	
	inline ValueAllocationInfo Class::GetValueAllocationInfo()
	{
		ValueAllocationInfo info;
		
		info.Size = mono_class_value_size(mInternal, &info.Alignment);
		return info;
	}
	
	inline Class::Fields Class::GetFields() const
	{
		return Fields(*this);
	}
	
	inline Field Class::GetField(const std::string& name) const
	{
		return mono_class_get_field_from_name(mInternal, name.c_str());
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
	inline Class GetStringClass()	{ return mono_get_string_class(); }
	
	inline Class GetArrayClass()	{ return mono_get_array_class(); }
	
	inline Class GetArrayClass(Class elementClass, uint32_t rank, bool bounded)
	{
		return mono_bounded_array_class_get(elementClass, rank, bounded);
	}
}

#endif
