#ifndef Krox_XrUi_Scenes_Elements_ElementBuffer_hpp
#define Krox_XrUi_Scenes_Elements_ElementBuffer_hpp

#include <memory>
#include <Kros/Utils/array_proxy.hpp>

#include "ElementFormat.hpp"
#include "ElementReference.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	class ElementBufferView;

	class ElementBuffer
	{
		public:
			ElementBuffer(ElementFormat elementFormat, size_t elementCount);

			ElementReference at(size_t i);

			ElementFormat GetElementFormat() const;
			size_t GetSize() const;
			std::byte* GetData();
			const std::byte* GetData() const;
			size_t GetElementCount() const;
			std::byte* GetElementPointer(size_t i);
			const std::byte* GetElementPointer(size_t i) const;

			template <typename T>
			ElementBufferView<T> GetView();

			template <typename T>
			ElementBufferView<const T> GetView() const;
		private:
			ElementFormat mElementFormat;
			size_t mElementCount;
			std::unique_ptr<std::byte[]> mData;
	};

	template <typename T>
	class ElementBufferView
	{
		public:
			ElementBufferView(ElementBuffer &buffer);

			T& operator [](size_t i);
			const T& operator [](size_t i) const;

			T& at(size_t i);
			const T& at(size_t i) const;

			T* data();
			const T* data() const;

			size_t size() const;
		private:
			ElementBuffer *mBuffer;
	};

	template <typename T>
	class ElementBufferView<const T>
	{
		public:
			ElementBufferView(const ElementBuffer &buffer);

			const T& operator [](size_t i) const;
			const T& at(size_t i) const;
			const T* data() const;
			size_t size() const;
		private:
			const ElementBuffer *mBuffer;
	};

	template <typename T>
	inline ElementBufferView<T> ElementBuffer::GetView()
	{
		return ElementBufferView<T>(*this);
	}

	template <typename T>
	inline ElementBufferView<const T> ElementBuffer::GetView() const
	{
		return ElementBufferView<const T>(*this);
	}

	template <typename T>
	inline ElementBufferView<T>::ElementBufferView(ElementBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementFieldTraits<T>::Format != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline ElementBufferView<const T>::ElementBufferView(const ElementBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementFieldTraits<T>::Format != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline T& ElementBufferView<T>::operator [](size_t i)
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i));
	}

	template <typename T>
	inline const T& ElementBufferView<T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i));
	}

	template <typename T>
	inline const T& ElementBufferView<const T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i));
	}

	template <typename T>
	inline T& ElementBufferView<T>::at(size_t i)
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& ElementBufferView<T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& ElementBufferView<const T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline T* ElementBufferView<T>::data()
	{
		return reinterpret_cast<T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* ElementBufferView<T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* ElementBufferView<const T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline size_t ElementBufferView<T>::size() const
	{
		return mBuffer->GetElementCount();
	}

	template <typename T>
	inline size_t ElementBufferView<const T>::size() const
	{
		return mBuffer->GetElementCount();
	}
}

#endif
