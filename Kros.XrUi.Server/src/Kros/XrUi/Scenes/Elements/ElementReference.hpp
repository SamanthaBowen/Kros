#ifndef Kros_XrUi_Scenes_ElementReference_hpp
#define Kros_XrUi_Scenes_ElementReference_hpp

#include "ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	class ElementReference
	{
		public:
			ElementReference(void* address, ElementFormat format);

			template <typename T>
			const ElementReference& operator =(T value) const;

			template <typename T>
			void Set(T value) const;

			template <typename T>
			void Set(T value, ElementFormat format) const;
		private:
			void* mPtr;
			ElementFormat mFormat;

			void SetIndirect(const void* valuePtr, ElementFormat format) const;
	};

	inline ElementReference::ElementReference(void* address, ElementFormat format) :
		mPtr(address),
		mFormat(format)
	{
	}

	template <typename T>
	inline const ElementReference& ElementReference::operator =(T value) const
	{
		Set(value);
		return *this;
	}

	template <typename T>
	inline void ElementReference::Set(T value) const
	{
		Set(value, ElementFieldTraits<T>::Format);
	}

	template <typename T>
	inline void ElementReference::Set(T value, ElementFormat format) const
	{
		SetIndirect(&value, format);
	}
}

#endif
