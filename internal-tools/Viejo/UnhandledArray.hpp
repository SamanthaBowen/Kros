#ifndef Viejo_UnhandledArray_hpp
#define Viejo_UnhandledArray_hpp

namespace Mono
{
	class Domain;
	class Class;
	class UnhandledObject;
	class Array;
	
	class UnhandledArray
	{
		friend Domain;
		friend Array;
		
		public:
			template <typename T>
			class ElementProxy;
			
			~UnhandledArray();
			
			MonoArray* GetInternal() const;
			
			operator UnhandledObject() const;
			
			Class GetClass() const;
			
			// TODO: template <typename T> T at(size_t pos) const;?
			
			// TODO: size_t size() const;
			// TODO: bool empty() const;
			
			template <typename T>
			T Get(size_t index);
			
			template <typename T>
			void Set(size_t index, T value);
		private:
			MonoArray* mInternal;
			
			UnhandledArray(const UnhandledArray& other) = delete;
			UnhandledArray(UnhandledArray&& other);
			
			UnhandledArray(MonoArray* internal);
	};
}

#include "Class.hpp"
#include "UnhandledObject.hpp"

namespace Mono
{
	inline UnhandledArray::UnhandledArray(UnhandledArray&& other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline UnhandledArray::UnhandledArray(MonoArray* internal) :
		mInternal(std::exchange(internal, nullptr)) // Erase the argument so the conservative scanner can collect.
	{
	}
	
	inline UnhandledArray::~UnhandledArray()
	{
		// Erase the internal pointer so the conservative scanner can collect.
		mInternal = nullptr;
	}
	
	inline MonoArray* UnhandledArray::GetInternal() const
	{
		return mInternal;
	}
	
	inline UnhandledArray::operator UnhandledObject() const
	{
		return (MonoObject*)(mInternal);
	}
	
	inline Class UnhandledArray::GetClass() const
	{
		return UnhandledObject(*this).GetClass();
	}
	
	template <typename T>
	T UnhandledArray::Get(size_t index)
	{
		Class class_ = GetClass();
		size_t elementSize = mono_array_element_size(class_.GetInternal());
		
		detail::TypeTraits<T>::Get
		(
			mono_array_addr_with_size(mInternal, elementSize, index),
			class_.GetElementClass(),
			std::bind
			(
				mono_object_get_domain,
				mInternal, std::placeholders::_1
			)
		);
	}
	
	template <typename T>
	void UnhandledArray::Set(size_t index, T value)
	{
		Class class_ = GetClass();
		size_t elementSize = mono_array_element_size(GetClass().GetInternal());
		
		detail::TypeTraits<T>::Set
		(
			mono_array_addr_with_size(mInternal, elementSize, index),
			class_.GetElementClass(),
			std::bind
			(
				mono_object_get_domain,
				mInternal, std::placeholders::_1
			)
		);
	}
}

#endif
