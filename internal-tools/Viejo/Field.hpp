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
			
			Field(const Field& other) = default;
			Field(Field&& other) = default;
			
			Field(MonoClassField* internal);
			
			~Field();
			
			operator MonoClassField*() const;
			
			inline bool operator ==(Field rhs) const;
			inline bool operator !=(Field rhs) const;
			
			size_t hash_code() const;
			
			MonoClassField* GetInternal() const;
			std::string GetName() const;
			Type GetType() const;
			size_t GetOffset() const;
		private:
			MonoClassField* mInternal;
	};
}

#include "Type.hpp"

namespace Mono
{
	/*
	inline Field::Field(Field &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	*/
	
	inline Field::Field(MonoClassField* internal) :
		mInternal(internal)
	{
	}
	
	inline Field::~Field()
	{
	}
	
	inline Field::operator MonoClassField*() const
	{
		return mInternal;
	}
	
	inline bool Field::operator ==(Field rhs) const
	{
		return mInternal == rhs.mInternal;
	}
	
	inline bool Field::operator !=(Field rhs) const
	{
		return mInternal != rhs.mInternal;
	}
	
	size_t Field::hash_code() const
	{
		return std::hash<MonoClassField*>()(mInternal);
	}
	
	inline MonoClassField* Field::GetInternal() const
	{
		return mInternal;
	}
	
	inline std::string Field::GetName() const
	{
		return std::string(mono_field_get_name(mInternal));
	}
	
	inline Type Field::GetType() const
	{
		return mono_field_get_type(mInternal);
	}
	
	inline size_t Field::GetOffset() const
	{
		return mono_field_get_offset(mInternal);
	}
}

namespace std
{
	template<>
	struct hash<Mono::Field>
	{
		size_t operator()(Mono::Field obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
