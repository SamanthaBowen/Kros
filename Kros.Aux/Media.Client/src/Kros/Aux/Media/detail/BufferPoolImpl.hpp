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

#ifndef Kros_Aux_Media_BufferPoolImpl_hpp
#define Kros_Aux_Media_BufferPoolImpl_hpp

#include <atomic>
#include <shared_mutex>
#include <type_traits>

#include <boost/lockfree/queue.hpp>

namespace Kros::Aux::Media::detail
{
	// TODO: Use Utils::object_pool.

	class BufferPoolImpl
	{
		public:
			BufferPoolImpl();
			~BufferPoolImpl();

			// TODO: Document that Allocate should only be called from a single thread, but that Free is supposed to be thread-safe.

			size_t GetBufferCapacity() const;
			void SetBufferCapacity(size_t bufferCapacity);
			std::unique_ptr<std::byte[]> Allocate(size_t size);
			void Free(std::unique_ptr<std::byte[]> buffer, size_t capacity);
		private:
			std::shared_mutex mCapacityMutex;

			boost::lockfree::queue<std::byte*> mBuffers;
			std::atomic_size_t mBufferCapacity;
			size_t mBuffersCount;

			void Create();
	};
}

#endif
