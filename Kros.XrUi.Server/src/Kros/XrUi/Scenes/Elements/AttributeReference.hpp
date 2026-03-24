/*
	Kros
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

// HACK:
#include "ElementFormat.hpp"

#ifndef Kros_XrUi_Scenes_AttributeReference_hpp
#define Kros_XrUi_Scenes_AttributeReference_hpp

namespace Kros::XrUi::Scenes
{
	class ElementReference;
	class ConstElementReference;

	class AttributeReference
	{
		public:
			AttributeReference(intptr_t offset, ElementFormat format);

			intptr_t GetOffset() const;
			const ElementFormat& GetFormat() const;

			ElementReference Get(ElementReference structReference) const;
			ConstElementReference Get(ConstElementReference structReference) const;
			ElementReference Get(void* structPointer) const;
			ConstElementReference Get(const void* structPointer) const;

			template <typename T>
			T Get(ConstElementReference structReference) const;

			template <typename T>
			T Get(const void* structPointer) const;

			template <typename T>
			void Set(ElementReference structReference, T value) const;

			template <typename T>
			void Set(void* structPointer, T value) const;

			template <typename T>
			void Set(ElementReference structReference, ConstElementReference valueReference) const;

			template <typename T>
			void Set(void* structPointer, ConstElementReference valueReference) const;
		private:
			intptr_t mOffset;
			ElementFormat mFormat;
	};
}

#include "ElementReference.hpp"

namespace Kros::XrUi::Scenes
{
	inline AttributeReference::AttributeReference(intptr_t offset, ElementFormat format) :
		mOffset(offset),
		mFormat(format)
	{
	}

	inline intptr_t AttributeReference::GetOffset() const
	{
		return mOffset;
	}

	inline const ElementFormat& AttributeReference::GetFormat() const
	{
		return mFormat;
	}

	inline ElementReference AttributeReference::Get(ElementReference structReference) const
	{
		return Get(structReference.data());
	}

	inline ConstElementReference AttributeReference::Get(ConstElementReference structReference) const
	{
		return Get(structReference.data());
	}

	inline ElementReference AttributeReference::Get(void* structPointer) const
	{
		return ElementReference((std::byte*)(structPointer) + mOffset, mFormat);
	}

	inline ConstElementReference AttributeReference::Get(const void* structPointer) const
	{
		return ConstElementReference((const std::byte*)(structPointer) + mOffset, mFormat);
	}

	template <typename T>
	inline T AttributeReference::Get(ConstElementReference structReference) const
	{
		return Get(structReference).Get<T>();
	}

	template <typename T>
	inline T AttributeReference::Get(const void* structPointer) const
	{
		return Get(structPointer).Get<T>();
	}

	template <typename T>
	inline void AttributeReference::Set(ElementReference structReference, T value) const
	{
		return Get(structReference).Set(value);
	}

	template <typename T>
	inline void AttributeReference::Set(void* structPointer, T value) const
	{
		return Get(structPointer).Set(value);
	}

	template <typename T>
	inline void AttributeReference::Set(ElementReference structReference, ConstElementReference valueReference) const
	{
		return Get(structReference).Set(valueReference);
	}

	template <typename T>
	inline void AttributeReference::Set(void* structPointer, ConstElementReference valueReference) const
	{
		return Get(structPointer).Set(valueReference);
	}
}

#endif
