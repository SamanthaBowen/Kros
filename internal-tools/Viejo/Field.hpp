#ifndef Viejo_Field_hpp
#define Viejo_Field_hpp

#include <string>
#include <mono/metadata/class.h>
#include <mono/metadata/debug-helpers.h>

namespace Mono
{
	class Type;
	
	class Field
	{
		public:
			using InternalType = MonoClassField;
			
			Field(const Field& other) = delete;
			Field(Field&& other);
			
			Field(InternalType* internal);
			
			~Field();
			
			InternalType* GetInternal();
			std::string GetName();
			Type GetType();
		private:
			InternalType* mInternal;
	};
}

#include "Type.hpp"

namespace Mono
{
	inline Field::Field(Field &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline Field::Field(InternalType* internal) :
		mInternal(internal)
	{
	}
	
	inline Field::~Field()
	{
	}
	
	inline MonoClassField* Field::GetInternal()
	{
		return mInternal;
	}
	
	inline std::string Field::GetName()
	{
		return std::string(mono_field_get_name(mInternal));
	}
	
	inline Type Field::GetType()
	{
		return mono_field_get_type(mInternal);
	}
}

#endif
