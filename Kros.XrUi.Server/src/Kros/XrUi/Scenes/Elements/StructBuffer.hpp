#ifndef Krox_XrUi_Scenes_Elements_StructBuffer_hpp
#define Krox_XrUi_Scenes_Elements_StructBuffer_hpp

#include <memory>
#include <Kros/Utils/array_proxy.hpp>
#include <Kros/Utils/Pointers/fake_ptr.hpp>

#include "StructFormat.hpp"
#include "ElementReference.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	class StructBufferView;

	class StructBuffer
	{
		public:
			class const_iterator;

			StructBuffer(StructFormat elementFormat, size_t elementCount);

			template <typename T, size_t L>
			StructBuffer(const std::array<T, L>& elements);

			ConstElementReference at(size_t i) const;
			ElementReference at(size_t i);

			const_iterator begin() const;
			const_iterator end() const;

			StructFormat GetElementFormat() const;
			size_t GetSize() const;
			std::byte* GetData();
			const std::byte* GetData() const;
			size_t GetElementCount() const;
			std::byte* GetElementPointer(size_t i);
			const std::byte* GetElementPointer(size_t i) const;

			Utils::array_view<const std::byte> GetBytes() const;

			template <typename T>
			StructBufferView<T> GetView();

			template <typename T>
			StructBufferView<const T> GetView() const;

			StructBuffer&& Reinterpret(StructFormat elementFormat) &&;
		private:
			StructFormat mElementFormat;
			size_t mElementCount;
			std::unique_ptr<std::byte[]> mData;
	};

	class StructBuffer::const_iterator
	{
		friend StructBuffer;

		public:
			bool operator ==(const_iterator rhs) const;
			bool operator !=(const_iterator rhs) const;

			ConstElementReference operator *() const;
			Utils::fake_ptr<ConstElementReference> operator ->() const;

			const_iterator& operator ++();
		private:
			const StructBuffer* mBuffer;
			size_t mIndex;

			const_iterator(const StructBuffer* buffer, size_t index);
	};

	template <typename T>
	class StructBufferView
	{
		public:
			StructBufferView(StructBuffer &buffer);

			T& operator [](size_t i);
			const T& operator [](size_t i) const;

			T& at(size_t i);
			const T& at(size_t i) const;

			T* data();
			const T* data() const;

			size_t size() const;
		private:
			StructBuffer* mBuffer;
	};

	template <typename T>
	class StructBufferView<const T>
	{
		public:
			StructBufferView(const StructBuffer &buffer);

			const T& operator [](size_t i) const;
			const T& at(size_t i) const;
			const T* data() const;
			size_t size() const;
		private:
			const StructBuffer *mBuffer;
	};

	template <typename T, size_t L>
	inline StructBuffer::StructBuffer(const std::array<T, L>& elements) :
		StructBuffer(ElementTraits<T>::GetFormat(), L)
	{
		auto view = GetView<T>();

		for (size_t i = 0; i < L; ++i)
			view[i] = elements[i];
	}

	inline StructBuffer::const_iterator::const_iterator(const StructBuffer* buffer, size_t index) :
		mBuffer(buffer),
		mIndex(index)
	{
	}

	inline bool StructBuffer::const_iterator::operator ==(const_iterator rhs) const
	{
		return
			(mBuffer == rhs.mBuffer) and
			(mIndex == rhs.mIndex);
	}

	inline bool StructBuffer::const_iterator::operator !=(const_iterator rhs) const
	{
		return !(*this == rhs);
	}

	inline ConstElementReference StructBuffer::const_iterator::operator *() const
	{
		return mBuffer->at(mIndex);
	}

	inline Utils::fake_ptr<ConstElementReference> StructBuffer::const_iterator::operator ->() const
	{
		return Utils::fake_ptr<ConstElementReference>(mBuffer->at(mIndex));
	}

	inline StructBuffer::const_iterator& StructBuffer::const_iterator::operator ++()
	{
		++mIndex;
		return *this;
	}

	template <typename T>
	inline StructBufferView<T> StructBuffer::GetView()
	{
		return StructBufferView<T>(*this);
	}

	template <typename T>
	inline StructBufferView<const T> StructBuffer::GetView() const
	{
		return StructBufferView<const T>(*this);
	}

	template <typename T>
	inline StructBufferView<T>::StructBufferView(StructBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementTraits<T>::GetFormat() != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline StructBufferView<const T>::StructBufferView(const StructBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementTraits<T>::GetFormat() != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline T& StructBufferView<T>::operator [](size_t i)
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i));
	}

	template <typename T>
	inline const T& StructBufferView<T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i));
	}

	template <typename T>
	inline const T& StructBufferView<const T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i));
	}

	template <typename T>
	inline T& StructBufferView<T>::at(size_t i)
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& StructBufferView<T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& StructBufferView<const T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline T* StructBufferView<T>::data()
	{
		return reinterpret_cast<T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* StructBufferView<T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* StructBufferView<const T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline size_t StructBufferView<T>::size() const
	{
		return mBuffer->GetElementCount();
	}

	template <typename T>
	inline size_t StructBufferView<const T>::size() const
	{
		return mBuffer->GetElementCount();
	}
}

#endif
