#ifndef Unicorn_Aux_Media_MappedMemory_hpp
#define Unicorn_Aux_Media_MappedMemory_hpp

#include <chrono>

#include "MessageFormat.hpp"

namespace Unicorn::Aux::Media
{
	class MappedMemory
	{
		public:
			MappedMemory();
			MappedMemory(const MappedMemory &other) = delete;
			MappedMemory(MappedMemory &&other);
			MappedMemory(void *data, size_t size);
			~MappedMemory();

			MappedMemory &operator=(MappedMemory &&rhs);

			std::byte *data();
			const std::byte *data() const;
			size_t size() const;
		private:
			std::byte *mData;
			size_t mSize;
	};

	inline std::byte *MappedMemory::data()
	{
		return mData;
	}

	inline const std::byte *MappedMemory::data() const
	{
		return mData;
	}

	inline size_t MappedMemory::size() const
	{
		return mSize;
	}
}

#endif
