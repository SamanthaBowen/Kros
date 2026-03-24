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

#ifndef Kros_Aux_Media_Buffer_hpp
#define Kros_Aux_Media_Buffer_hpp

#include <memory>
#include <span>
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

			operator std::span<std::byte>();
			operator std::span<const std::byte>() const;

			Buffer& operator =(const Buffer& other);
			Buffer& operator =(Buffer&& other);

			std::byte& operator[](size_t i);
			const std::byte& operator[](size_t i) const;

			void reset(size_t size = 0);

			size_t size() const;
			std::byte* data();
			const std::byte* data() const;

			std::span<std::byte> ToSpan();
			std::span<const std::byte> ToSpan() const;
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

	inline Buffer::operator std::span<std::byte>()
	{
		return std::span<std::byte>(data(), size());
	}

	inline Buffer::operator std::span<const std::byte>() const
	{
		return std::span<const std::byte>(data(), size());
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

	inline std::span<std::byte> Buffer::ToSpan()
	{
		return std::span<std::byte>(*this);
	}

	inline std::span<const std::byte> Buffer::ToSpan() const
	{
		return std::span<const std::byte>(*this);
	}
}

#endif
