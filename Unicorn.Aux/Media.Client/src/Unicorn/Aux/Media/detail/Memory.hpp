#ifndef Unicorn_Aux_Media_detail_Memory_hpp
#define Unicorn_Aux_Media_detail_Memory_hpp

#include <functional>
#include <Unicorn/Utils/Memory/unique_array.hpp>

namespace Unicorn::Aux::Media::detail
{
	class Memory
	{
		public:
			using Deleter = std::function<void (std::byte *data, size_t size)>;

			Memory();
			Memory(const Memory &other) = delete;
			Memory(Memory &&other);
			Memory(void *data, size_t size, Deleter &&customDeleter);
			Memory(Utils::unique_array<std::byte> &&array);
			~Memory();

			Memory &operator=(Memory &&rhs);

			std::byte *data();
			const std::byte *data() const;
			size_t size() const;

			void initialize(size_t size);
		private:
			std::byte *mData;
			size_t mSize;
			std::function<void (std::byte *data, size_t size)> mCustomDeleter;
	};

	inline std::byte *Memory::data()
	{
		return mData;
	}

	inline const std::byte *Memory::data() const
	{
		return mData;
	}

	inline size_t Memory::size() const
	{
		return mSize;
	}
}

#endif
