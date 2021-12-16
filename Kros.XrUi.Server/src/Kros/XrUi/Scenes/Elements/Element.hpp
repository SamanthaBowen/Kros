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
