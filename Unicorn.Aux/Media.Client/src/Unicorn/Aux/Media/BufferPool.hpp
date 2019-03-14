#ifndef Unicorn_Aux_Media_BufferPool_hpp
#define Unicorn_Aux_Media_BufferPool_hpp

#include <memory>

#include "Buffer.hpp"

namespace Unicorn::Aux::Media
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
