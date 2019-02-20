#ifndef Unicorn_Aux_Media_detail_Pipe_hpp
#define Unicorn_Aux_Media_detail_Pipe_hpp

#include <functional>
#include <unordered_map>
#include <Unicorn/Utils/poly_flyweight.hpp>

#include "../Message.hpp"
#include "../MessageFormat.hpp"
#include "../Pool.hpp"

namespace Unicorn::Aux::Media
{
	class Source;
	class InStream;
	class OutStream;

	namespace detail
	{
		class Pipe
		{
			friend Media::Source;
			friend Media::InStream;
			friend Media::OutStream;

			private:
				template <typename... TPools>
				Pipe(TPools&&... pools);

				const PoolBase &GetPool(const Utils::poly_flyweight<MessageFormat> &format) const;

				template <typename TMessage>
				Pool<TMessage> &GetPool(const Utils::poly_flyweight<typename TMessage::Format> &format);

				template <typename TMessage>
				TMessage &GetBuffer(const Utils::poly_flyweight<typename TMessage::Format> &format, size_t index);

				size_t GetBuffersCount(const Utils::poly_flyweight<MessageFormat> &format) const;

				bool TryReadAny(const std::function<void (const Message &message)> &consumer);

				// TODO: Allow OutStream to get handle to pool without allowing direct pool manipulation, so we don't have to keep fetching the pool.
				bool Consume(const Utils::poly_flyweight<MessageFormat> &format, size_t &index);
				void Release(const Utils::poly_flyweight<MessageFormat> &format, size_t index);

				template <typename TMessage>
				void Write(const Utils::poly_flyweight<typename TMessage::Format> &format, const std::function<void (TMessage &message)> &producer);

				bool Allocate(const Utils::poly_flyweight<MessageFormat> &format, size_t &index);
				void Produce(const Utils::poly_flyweight<MessageFormat> &format, size_t index);
			private:
				std::vector<std::unique_ptr<PoolBase>> mPools;

				boost::lockfree::queue
				<
					size_t,
					boost::lockfree::fixed_sized<true>
				>
				mReadQueue;

				std::unordered_map<Utils::poly_flyweight<MessageFormat>, size_t> mPoolIndexesByFormat;

				template <typename TPool>
				void AddPool(TPool &&pool);

				void AddPools();

				template <typename TPool0, typename... TPoolsR>
				void AddPools(TPool0&& pool0, TPoolsR&&... pools);
		};

		template <typename... TPools>
		inline Pipe::Pipe(TPools&&... pools) :
			mReadQueue(sizeof...(pools))
		{
			mPools.reserve(sizeof...(pools));
			AddPools(std::forward<TPools>(pools)...);
		}

		template <typename TMessage>
		Pool<TMessage> &Pipe::GetPool(const Utils::poly_flyweight<typename TMessage::Format> &format)
		{
			return static_cast<Pool<TMessage> &>(*mPools[mPoolIndexesByFormat.at(format)]);
		}

		template <typename TMessage>
		TMessage &Pipe::GetBuffer(const Utils::poly_flyweight<typename TMessage::Format> &format, size_t index)
		{
			return GetPool<TMessage>(format).GetBuffer(index);
		}

		template <typename TMessage>
		void Pipe::Write(const Utils::poly_flyweight<typename TMessage::Format> &format, const std::function<void (TMessage &message)> &producer)
		{
			size_t poolIndex = mPoolIndexesByFormat.at(format);

			PoolBase &pool = *mPools[poolIndex];
			size_t bufferIndex;

			if (pool.Allocate(bufferIndex))
			{
				producer(static_cast<TMessage &>(pool.GetBuffer(bufferIndex)));
				pool.Produce(bufferIndex);
				mReadQueue.push(poolIndex);
			}
			else
			{
				// TODO: Pool Exhaustion Behavior
				throw std::logic_error("Pool Exhaustion Behavior not yet implemented.");
			}
		}

		template <typename TPool>
		inline void Pipe::AddPool(TPool &&pool)
		{
			size_t index = mPools.size();
			mPoolIndexesByFormat.emplace(pool.GetFormat(), index);
			mPools.push_back(std::make_unique<TPool>(std::move(pool)));
		}

		inline void Pipe::AddPools()
		{
		}

		template <typename TPool0, typename... TPoolsR>
		inline void Pipe::AddPools(TPool0&& pool0, TPoolsR&&... poolsR)
		{
			AddPool(std::forward<TPool0>(pool0));
			AddPools(std::forward<TPoolsR>(poolsR)...);
		}
	}
}

#endif
