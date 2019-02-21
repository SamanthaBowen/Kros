#ifndef Unicorn_Aux_Media_Pool_hpp
#define Unicorn_Aux_Media_Pool_hpp

#include <vector>
#include <boost/lockfree/queue.hpp>
#include <Unicorn/Utils/poly_flyweight.hpp>

namespace Unicorn::Aux::Media
{
	class Message;

	namespace detail
	{
		class Pipe;
	}

	class PoolBase
	{
		friend Media::detail::Pipe;

		public:
			virtual ~PoolBase() = default;

			virtual Utils::poly_flyweight<MessageFormat> GetFormat() const = 0;
			virtual size_t GetBuffersCount() const = 0;
		protected:
			virtual Message &GetBuffer(size_t index) = 0;

			virtual bool HasConsumables() const = 0;
			virtual bool Consume(size_t &index) = 0;
			virtual void Release(size_t index) = 0;

			virtual bool Allocate(size_t &index) = 0;
			virtual void Produce(size_t index) = 0;
	};

	template <typename TMessage>
	class Pool final :
		public PoolBase
	{
		public:
			Pool(Pool<TMessage> &&other);
			Pool(typename TMessage::Format format, size_t buffersCount);
			virtual ~Pool() = default;

			virtual Utils::poly_flyweight<MessageFormat> GetFormat() const override;

			virtual size_t GetBuffersCount() const override final;
			virtual TMessage &GetBuffer(size_t index) override final;

			virtual bool HasConsumables() const override final;
			virtual bool Consume(size_t &index) override final;
			virtual void Release(size_t index) override final;

			virtual bool Allocate(size_t &index) override final;
			virtual void Produce(size_t index) override final;
		private:
			using LockfreeIndexQueue =
				boost::lockfree::queue
				<
					size_t,
					boost::lockfree::fixed_sized<true>
				>;

			Utils::poly_flyweight<typename TMessage::Format> mFormat;
			std::vector<TMessage> mBuffers;

			std::unique_ptr<LockfreeIndexQueue> mToWriter;

			std::unique_ptr<LockfreeIndexQueue> mToReader;
	};
}

#include "Message.hpp"

namespace Unicorn::Aux::Media
{
	template <typename TMessage>
	inline Pool<TMessage>::Pool(Pool<TMessage> &&other) :
		mFormat(std::move(other.mFormat)),
		mBuffers(std::move(other.mBuffers)),
		mToWriter(std::move(other.mToWriter)),
		mToReader(std::move(other.mToReader))
	{
	}

	template <typename TMessage>
	inline Pool<TMessage>::Pool(typename TMessage::Format format, size_t buffersCount) :
		mFormat(format),
		mToWriter(std::make_unique<LockfreeIndexQueue>(buffersCount)),
		mToReader(std::make_unique<LockfreeIndexQueue>(buffersCount))
	{
		mBuffers.reserve(buffersCount);

		for (size_t i = 0; i < buffersCount; ++i)
		{
			mBuffers.emplace_back(mFormat);
			mToWriter->push(i);
		}
	}

	template <typename TMessage>
	inline Utils::poly_flyweight<MessageFormat> Pool<TMessage>::GetFormat() const
	{
		return mFormat;
	}

	template <typename TMessage>
	inline size_t Pool<TMessage>::GetBuffersCount() const
	{
		return mBuffers.size();
	}

	template <typename TMessage>
	inline TMessage &Pool<TMessage>::GetBuffer(size_t index)
	{
		return mBuffers.at(index);
	}

	template <typename TMessage>
	inline bool Pool<TMessage>::HasConsumables() const
	{
		return !mToReader->empty();
	}

	template <typename TMessage>
	inline bool Pool<TMessage>::Consume(size_t &index)
	{
		return mToReader->pop(index);
	}

	template <typename TMessage>
	inline void Pool<TMessage>::Release(size_t index)
	{
		mToWriter->push(index);
	}

	template <typename TMessage>
	inline bool Pool<TMessage>::Allocate(size_t &index)
	{
		return mToWriter->pop(index);
	}

	template <typename TMessage>
	inline void Pool<TMessage>::Produce(size_t index)
	{
		mToReader->push(index);
	}
}

#endif
