#ifndef Unicorn_Aux_Media_detail_Pipe_hpp
#define Unicorn_Aux_Media_detail_Pipe_hpp

#include <functional>
#include <unordered_map>
#include <Unicorn/Utils/poly_flyweight.hpp>

#include "../Message.hpp"
#include "../MessageFormat.hpp"
#include "../StreamFormat.hpp"
#include "../Pool.hpp"
#include "../PoolStrategy.hpp"
#include "../FormatChange.hpp"

namespace Unicorn::Aux::Media
{
	class Sink;
	class Source;
	class InStream;
	class OutStream;

	namespace detail
	{
		class Pipe
		{
			friend Media::Sink;
			friend Media::Source;
			friend Media::InStream;
			friend Media::OutStream;

			private:
				Pipe(std::unique_ptr<PoolStrategy> &&poolStrategy);

				const PoolBase &GetPool(const Utils::poly_flyweight<MessageFormat> &format) const;

				template <typename TMessage>
				Pool<TMessage> &GetPool(const Utils::poly_flyweight<typename TMessage::Format> &format);

				template <typename TMessage>
				TMessage &GetBuffer(const Utils::poly_flyweight<typename TMessage::Format> &format, size_t index);

				size_t GetBuffersCount(const Utils::poly_flyweight<MessageFormat> &format) const;

				bool TryReadAny(const std::function<void (const Message &message)> &consumer);

				// TODO: Allow OutStream to get handle to pool without allowing direct pool manipulation, so we don't have to keep fetching the pool.
				//bool Consume(const Utils::poly_flyweight<MessageFormat> &format, size_t &index);
				//void Release(const Utils::poly_flyweight<MessageFormat> &format, size_t index);

				template <typename TMessage>
				void Write(const Utils::poly_flyweight<typename TMessage::Format> &format, const std::function<void (TMessage &message)> &producer);

				bool Allocate(const Utils::poly_flyweight<MessageFormat> &format, size_t &index);
				void Produce(const Utils::poly_flyweight<MessageFormat> &format, size_t index);
			private:
				std::unique_ptr<PoolStrategy> mPoolStrategy;
				std::unordered_map<PoolBase*, std::unique_ptr<PoolBase>> mPools;
				Utils::poly_flyweight<StreamFormat> mCurrentFormat;

				boost::lockfree::queue<PoolBase*> mReadQueue;

				std::unordered_map<Utils::poly_flyweight<MessageFormat>, PoolBase*> mPoolsByFormat;

				void SetCurrentFormat(const Utils::poly_flyweight<StreamFormat> &format);
				void AddPool(const Utils::poly_flyweight<MessageFormat> &messageFormat);
		};

		template <typename TMessage>
		Pool<TMessage> &Pipe::GetPool(const Utils::poly_flyweight<typename TMessage::Format> &format)
		{
			return static_cast<Pool<TMessage> &>(*mPoolsByFormat.at(format));
		}

		template <typename TMessage>
		TMessage &Pipe::GetBuffer(const Utils::poly_flyweight<typename TMessage::Format> &format, size_t index)
		{
			return GetPool<TMessage>(format).GetBuffer(index);
		}

		template <typename TMessage>
		void Pipe::Write(const Utils::poly_flyweight<typename TMessage::Format> &format, const std::function<void (TMessage &message)> &producer)
		{
			PoolBase *pool = mPoolsByFormat[format];
			size_t bufferIndex;

			if (pool->Allocate(bufferIndex))
			{
				auto &buffer = static_cast<TMessage &>(pool->GetBuffer(bufferIndex));

				producer(buffer);

				if (const auto formatChange = dynamic_cast<const FormatChange *>(&buffer))
					SetCurrentFormat(formatChange->GetStreamFormat());

				pool->Produce(bufferIndex);
				mReadQueue.push(pool);
			}
			else
			{
				// TODO: Pool Exhaustion Behavior
				throw std::logic_error("Pool Exhaustion Behavior not yet implemented.");
			}
		}
	}
}

#endif
