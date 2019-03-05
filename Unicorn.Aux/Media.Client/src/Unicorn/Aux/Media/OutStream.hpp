#ifndef Unicorn_Aux_Media_OutStream_hpp
#define Unicorn_Aux_Media_OutStream_hpp

#include <functional>
#include <unordered_map>
#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

#include "Message.hpp"
#include "MessageFormat.hpp"
#include "Pool.hpp"
#include "detail/Pipe.hpp"

namespace Unicorn::Aux::Media
{
	class Sink;
	class Source;

	class OutStream
	{
		friend Media::Sink;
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

			void Write(const Message &message);
			void Write(Message &&message);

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
			OutStream(std::shared_ptr<detail::Pipe> &&pipe);
	};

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
