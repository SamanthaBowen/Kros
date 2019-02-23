#ifndef Unicorn_Aux_Media_Video_Buffer_hpp
#define Unicorn_Aux_Media_Video_Buffer_hpp

#include <Unicorn/Utils/array_proxy.hpp>
#include <Unicorn/Utils/Memory/unique_array.hpp>

#include "Unicorn/Aux/Media/detail/Memory.hpp"
#include "BufferFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class Buffer
	{
		public:
			class Plane
			{
				friend class Video::Buffer;

				public:
					Plane(const Plane &other);
					Plane(Plane &&other);
					Plane(const BufferFormat::PlaneFormat &format);

					Plane &operator =(const Plane &rhs);
					Plane &operator =(Plane &&rhs);

					void InitializeData(size_t dataMaxSize);
					void InitializeData(detail::Memory &&memory);

					void *GetData();
					const void *GetData() const;
					size_t GetDataMaxSize() const;
					size_t GetDataSize() const;
					void SetDataSize(size_t dataSize);
				private:
					detail::Memory mMemory;
					size_t mDataSize;
			};

			Buffer(const BufferFormat &format);

			const BufferFormat &GetFormat() const;
			Utils::array_proxy<Plane> GetPlanes();
			Utils::array_view<Plane> GetPlanes() const;
			Plane &GetPlane(size_t index);
			const Plane &GetPlane(size_t index) const;
		private:
			BufferFormat mFormat;
			std::vector<Plane> mPlanes;
	};

	inline void *Buffer::Plane::GetData()
	{
		return mMemory.data();
	}

	inline const void *Buffer::Plane::GetData() const
	{
		return mMemory.data();
	}

	inline size_t Buffer::Plane::GetDataMaxSize() const
	{
		return mMemory.size();
	}

	inline size_t Buffer::Plane::GetDataSize() const
	{
		return mDataSize;
	}

	inline void Buffer::Plane::SetDataSize(size_t dataSize)
	{
		mDataSize = dataSize;
	}

	inline const BufferFormat &Buffer::GetFormat() const
	{
		return mFormat;
	}

	inline Utils::array_proxy<Buffer::Plane> Buffer::GetPlanes()
	{
		return Utils::array_proxy<Buffer::Plane>(mPlanes.data(), mPlanes.size());
	}

	inline Utils::array_view<Buffer::Plane> Buffer::GetPlanes() const
	{
		return Utils::array_view<Buffer::Plane>(mPlanes.data(), mPlanes.size());
	}

	inline Buffer::Plane &Buffer::GetPlane(size_t index)
	{
		return mPlanes.at(index);
	}

	inline const Buffer::Plane &Buffer::GetPlane(size_t index) const
	{
		return mPlanes.at(index);
	}
}

#endif
