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

#ifndef Krox_XrUi_Scenes_Elements_Element_hpp
#define Krox_XrUi_Scenes_Elements_Element_hpp

#include <memory>
#include <Kros/Utils/array_proxy.hpp>
#include <Kros/Utils/Pointers/fake_ptr.hpp>

#include "ElementFormat.hpp"
#include "ElementReference.hpp"

namespace Kros::XrUi::Scenes
{
	class Element
	{
		public:
			template <typename T>
			Element(T value);

			bool operator ==(const Element& rhs) const;
			bool operator !=(const Element& rhs) const;
		private:
			ElementFormat mElementFormat;
			std::unique_ptr<std::byte[]> mData;

			ConstElementReference GetReference() const;
			ElementReference GetReference();
	};

	template <typename T>
	inline Element::Element(T value) :
		mElementFormat(ElementTraits<T>::GetFormat()),
		mData(std::make_unique<std::byte[]>(mElementFormat.TryGetSizeInBytes().value()))
	{
		GetReference().Set(value);
	}

	inline bool Element::operator ==(const Element& rhs) const
	{
		return
			(mElementFormat == rhs.mElementFormat) and
			(std::equal(mData.get(), mData.get() + mElementFormat.GetMinimumSizeInBytes(), rhs.mData.get()));
	}

	inline bool Element::operator !=(const Element& rhs) const
	{
		return !(*this == rhs);
	}

	inline ConstElementReference Element::GetReference() const
	{
		return ConstElementReference(mData.get(), mElementFormat);
	}

	inline ElementReference Element::GetReference()
	{
		return ElementReference(mData.get(), mElementFormat);
	}
}

#endif
