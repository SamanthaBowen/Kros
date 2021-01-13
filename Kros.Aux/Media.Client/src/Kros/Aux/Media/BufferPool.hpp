#ifndef Kros_Aux_Media_BufferPool_hpp
#define Kros_Aux_Media_BufferPool_hpp

#include <memory>

#include "Buffer.hpp"

namespace Kros::Aux::Media
{
	class Buffer;

	namespace detail
	{
		class BufferPoolImpl;
	}

	class BufferPool
	{
		public:
			BufferPool();

			Buffer Allocate(size_t size);
		private:
			std::shared_ptr<detail::BufferPoolImpl> mImpl;
	};
}

#endif
