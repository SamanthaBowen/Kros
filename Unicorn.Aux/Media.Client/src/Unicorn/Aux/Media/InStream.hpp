#ifndef Unicorn_Aux_Media_InStream_hpp
#define Unicorn_Aux_Media_InStream_hpp

#include <functional>
#include <optional>
#include <unordered_map>

#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

#include "Message.hpp"
#include "MessageFormat.hpp"
#include "MessageReadHandle.hpp"
#include "Pool.hpp"
#include "detail/Pipe.hpp"

namespace Unicorn::Aux::Media
{
	class Sink;
	class Source;

	class InStream
	{
		friend Media::Sink;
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

			std::optional<MessageReadHandle> TryReadAny();
			bool TryReadAny(const std::function<void (const Message &message)> &consumer);
		private:
			std::shared_ptr<detail::Pipe> mPipe;

			InStream(const std::shared_ptr<detail::Pipe> &pipe);
			InStream(std::shared_ptr<detail::Pipe> &&pipe);
	};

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

	inline std::optional<MessageReadHandle> InStream::TryReadAny()
	{
		return mPipe->TryReadAny();
	}

	inline bool InStream::TryReadAny(const std::function<void (const Message &message)> &consumer)
	{
		const auto handle = mPipe->TryReadAny();

		if (handle)
		{
			consumer(**handle);
			return true;
		}
		else
			return false;
	}
}

#endif
