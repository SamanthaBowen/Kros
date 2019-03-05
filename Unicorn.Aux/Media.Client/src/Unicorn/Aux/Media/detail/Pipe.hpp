#ifndef Unicorn_Aux_Media_detail_Pipe_hpp
#define Unicorn_Aux_Media_detail_Pipe_hpp

#include <functional>
#include <optional>
#include <unordered_map>

#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

#include "../Message.hpp"
#include "../MessageFormat.hpp"
#include "../StreamFormat.hpp"
#include "../Pool.hpp"
#include "../PoolStrategy.hpp"
#include "../FormatChange.hpp"
#include "../MessageReadHandle.hpp"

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
			friend Media::MessageReadHandle;

			public:
				const PoolBase &GetPool(const Utils::poly_flyweight<MessageFormat> &format) const;

				template <typename TMessage>
				Pool<TMessage> &GetPool(const Utils::poly_flyweight<typename TMessage::Format> &format);

				template <typename TMessage>
				TMessage &GetBuffer(const Utils::poly_flyweight<typename TMessage::Format> &format, size_t index);

				size_t GetBuffersCount(const Utils::poly_flyweight<MessageFormat> &format) const;

				std::optional<MessageReadHandle> TryReadAny();

				// TODO: Allow OutStream to get handle to pool without allowing direct pool manipulation, so we don't have to keep fetching the pool.
				//bool Consume(const Utils::poly_flyweight<MessageFormat> &format, size_t &index);
				//void Release(const Utils::poly_flyweight<MessageFormat> &format, size_t index);

				// TODO: Have these three write methods use the same code, rather than copied code.

				void Write(const Message &message);
				void Write(Message &&message);

				template <typename TMessage>
				void Write(const Utils::poly_flyweight<typename TMessage::Format> &format, const std::function<void (TMessage &message)> &producer);

				// TODO: Allocate doesn't/can't utilize PoolExhaustionBehavior.
				bool Allocate(const Utils::poly_flyweight<MessageFormat> &format, size_t &index);
				void Produce(const Utils::poly_flyweight<MessageFormat> &format, size_t index);
			private:
				std::shared_ptr<Source> mKeepAliveSource;
				std::shared_ptr<Sink> mKeepAliveSink;

				std::unique_ptr<PoolStrategy> mPoolStrategy;
				std::unordered_map<PoolBase*, std::unique_ptr<PoolBase>> mPools;
				Utils::poly_flyweight<StreamFormat> mCurrentFormat;

				boost::lockfree::queue<PoolBase*> mReadQueue;

				std::unordered_map<Utils::poly_flyweight<MessageFormat>, PoolBase*> mPoolsByFormat;

				Pipe(Source *source, Sink *sink, std::unique_ptr<PoolStrategy> &&poolStrategy);

				void SetCurrentFormat(const Utils::poly_flyweight<StreamFormat> &format);
				void AddPool(const Utils::poly_flyweight<MessageFormat> &messageFormat);

				void Release(PoolBase *pool, size_t bufferIndex);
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

			while (!pool->Allocate(bufferIndex))
			{
				// TODO: Implement DropEarliest
				//bool foundAlternativeBuffer = false;

				switch (pool->GetExhaustionBehavior())
				{
					case PoolExhaustionBehavior::ThrowException:
						throw std::runtime_error("Pool Exhausted");
					case PoolExhaustionBehavior::DropNew:
						return;
				}

				//if (foundAlternativeBuffer)
				//	break;
			}

			auto &buffer = static_cast<TMessage &>(pool->GetBuffer(bufferIndex));

			producer(buffer);
			buffer.SetOutputTimestamp(std::chrono::steady_clock::now());

			if (const auto formatChange = dynamic_cast<const FormatChange *>(&buffer))
				SetCurrentFormat(formatChange->GetStreamFormat());

			pool->Produce(bufferIndex);
			mReadQueue.push(pool);
		}
	}
}

#endif
