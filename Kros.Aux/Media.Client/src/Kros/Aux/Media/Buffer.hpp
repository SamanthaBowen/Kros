#ifndef Kros_Aux_Media_Buffer_hpp
#define Kros_Aux_Media_Buffer_hpp

#include <memory>
#include <utility>
#include <Kros/Utils/array_proxy.hpp>

namespace Kros::Aux::Media
{
	namespace detail
	{
		class BufferPoolImpl;
	}

	class BufferPool;

	class Buffer
	{
		friend Media::BufferPool;

		public:
			Buffer(Buffer&& other);
			Buffer(size_t size);

			~Buffer();

			operator Utils::array_proxy<std::byte>();
			operator Utils::array_view<std::byte>() const;

			Buffer& operator =(const Buffer& other);
			Buffer& operator =(Buffer&& other);

			std::byte& operator[](size_t i);
			const std::byte& operator[](size_t i) const;

			void reset(size_t size = 0);

			size_t size() const;
			std::byte* data();
			const std::byte* data() const;

			Utils::array_proxy<std::byte> ToArrayProxy();
			Utils::array_view<std::byte> ToArrayProxy() const;
		private:
			std::shared_ptr<detail::BufferPoolImpl> mPool;
			std::unique_ptr<std::byte[]> mData;
			size_t mCapacity;
			size_t mSize;

			Buffer
			(
				const std::shared_ptr<detail::BufferPoolImpl> &pool,
				std::unique_ptr<std::byte[]> data,
				size_t capacity,
				size_t size
			);

			Buffer
			(
				std::shared_ptr<detail::BufferPoolImpl> &&pool,
				std::unique_ptr<std::byte[]> data,
				size_t capacity,
				size_t size
			);
	};

	inline Buffer::Buffer(Buffer&& other) :
		mPool(std::move(other.mPool)),
		mData(std::move(other.mData)),
		mCapacity(std::exchange(other.mCapacity, 0)),
		mSize(std::exchange(other.mSize, 0))
	{
	}

	inline Buffer& Buffer::operator =(Buffer&& other)
	{
		std::swap(mPool, other.mPool);
		std::swap(mData, other.mData);
		std::swap(mCapacity, other.mCapacity);
		std::swap(mSize, other.mSize);

		return *this;
	}

	inline std::byte& Buffer::operator[](size_t i)
	{
		return *(data() + i);
	}

	inline const std::byte& Buffer::operator[](size_t i) const
	{
		return *(data() + i);
	}

	inline Buffer::operator Utils::array_proxy<std::byte>()
	{
		return Utils::array_proxy<std::byte>(data(), size());
	}

	inline Buffer::operator Utils::array_view<std::byte>() const
	{
		return Utils::array_view<std::byte>(data(), size());
	}

	inline size_t Buffer::size() const
	{
		return mSize;
	}

	inline std::byte* Buffer::data()
	{
		return mData.get();
	}

	inline const std::byte* Buffer::data() const
	{
		return mData.get();
	}

	inline Utils::array_proxy<std::byte> Buffer::ToArrayProxy()
	{
		return Utils::array_proxy<std::byte>(*this);
	}

	inline Utils::array_view<std::byte> Buffer::ToArrayProxy() const
	{
		return Utils::array_view<std::byte>(*this);
	}
}

#endif
