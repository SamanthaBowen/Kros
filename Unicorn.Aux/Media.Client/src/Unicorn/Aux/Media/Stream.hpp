#ifndef Unicorn_Aux_Media_Stream_hpp
#define Unicorn_Aux_Media_Stream_hpp

#include <functional>
#include <unordered_map>
#include <Unicorn/Utils/poly_flyweight.hpp>

#include "Message.hpp"
#include "MessageFormat.hpp"
#include "Pool.hpp"
#include "detail/Pipe.hpp"

namespace Unicorn::Aux::Media
{
	class Source;

	class InStream
	{
		friend Media::Source;

		public:
			/*
			template <typename TMessage>
			void Initialize
			(
				const Utils::poly_flyweight<typename TMessage::Format> &format,
				const std::function<void (size_t index, const TMessage &message)> &bufferInitializer
			);
			*/

			bool TryReadAny(const std::function<void (const Message &message)> &consumer);
		private:
			std::shared_ptr<detail::Pipe> mPipe;

			InStream(const std::shared_ptr<detail::Pipe> &pipe);
	};

	class OutStream
	{
		friend Media::Source;

		public:
			/*
			template <typename TMessage>
			void Initialize
			(
				const Utils::poly_flyweight<typename TMessage::Format> &format,
				const std::function<void (size_t index, TMessage &message)> &bufferInitializer
			);
			*/

			template <typename TMessage>
			void Write(const Utils::poly_flyweight<typename TMessage::Format> &format, const std::function<void (TMessage &message)> &producer);

			template <typename TMessage>
			TMessage &GetBuffer(const Utils::poly_flyweight<typename TMessage::Format> &format, size_t index);

			size_t GetBuffersCount(const Utils::poly_flyweight<MessageFormat> &format) const;
			bool Allocate(const Utils::poly_flyweight<MessageFormat> &format, size_t &index);
			void Produce(const Utils::poly_flyweight<MessageFormat> &format, size_t index);
		private:
			std::shared_ptr<detail::Pipe> mPipe;

			OutStream(const std::shared_ptr<detail::Pipe> &pipe);
	};

	inline InStream::InStream(const std::shared_ptr<detail::Pipe> &pipe) :
		mPipe(pipe)
	{
	}

	/*
	template <typename TMessage>
	inline void InStream::Initialize
	(
		const Utils::poly_flyweight<typename TMessage::Format> &format,
		const std::function<void (size_t index, const TMessage &message)> &bufferInitializer
	)
	{
		return mPipe->Initialize(format, bufferInitializer);
	}
	*/

	bool InStream::TryReadAny(const std::function<void (const Message &message)> &consumer)
	{
		return mPipe->TryReadAny(consumer);
	}

	inline OutStream::OutStream(const std::shared_ptr<detail::Pipe> &pipe) :
		mPipe(pipe)
	{
	}

	/*
	template <typename TMessage>
	inline void OutStream::Initialize
	(
		const Utils::poly_flyweight<typename TMessage::Format> &format,
		const std::function<void (size_t index, TMessage &message)> &bufferInitializer
	)
	{
		return mPipe->Initialize(format, bufferInitializer);
	}
	*/

	template <typename TMessage>
	inline void OutStream::Write(const Utils::poly_flyweight<typename TMessage::Format> &format, const std::function<void (TMessage &message)> &producer)
	{
		return mPipe->Write(format, producer);
	}

	inline size_t OutStream::GetBuffersCount(const Utils::poly_flyweight<MessageFormat> &format) const
	{
		return mPipe->GetBuffersCount(format);
	}

	template <typename TMessage>
	TMessage &OutStream::GetBuffer(const Utils::poly_flyweight<typename TMessage::Format> &format, size_t index)
	{
		return mPipe->GetBuffer<TMessage>(format, index);
	}

	inline bool OutStream::Allocate(const Utils::poly_flyweight<MessageFormat> &format, size_t &index)
	{
		return mPipe->Allocate(format, index);
	}

	inline void OutStream::Produce(const Utils::poly_flyweight<MessageFormat> &format, size_t index)
	{
		return mPipe->Produce(format, index);
	}
}

#endif
