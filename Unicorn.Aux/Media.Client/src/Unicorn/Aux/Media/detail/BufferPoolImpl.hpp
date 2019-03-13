#ifndef Unicorn_Aux_Media_BufferPoolImpl_hpp
#define Unicorn_Aux_Media_BufferPoolImpl_hpp

#include <deque>

namespace Unicorn::Aux::Media::detail
{
	class BufferPoolImpl
	{
		public:
			size_t GetBufferCapacity() const;

			std::unique_ptr<std::byte[]> Allocate(size_t size);
			void Free(std::unique_ptr<std::byte[]> buffer, size_t capacity);
		private:
			std::deque<std::unique_ptr<std::byte[]>> mBuffers;
			size_t mBufferCapacity;
	};
}

#endif
