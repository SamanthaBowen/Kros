#ifndef Unicorn_Aux_Media_MessageReadHandle_hpp
#define Unicorn_Aux_Media_MessageReadHandle_hpp

#include <chrono>

#include "Message.hpp"

namespace Unicorn::Aux::Media
{
	namespace detail
	{
		class Pipe;
	}

	class MessageReadHandle
	{
		friend detail::Pipe;

		public:
			MessageReadHandle(MessageReadHandle &&other);
			MessageReadHandle(const MessageReadHandle &other) = delete;
			~MessageReadHandle();

			operator const Message *() const;

			MessageReadHandle &operator=(MessageReadHandle &&rhs);
			const Message &operator *() const;
			const Message *operator ->() const;

			const Message *get() const;
		private:
			MessageReadHandle(detail::Pipe *pipe, PoolBase *pool, size_t buferIndex);

			detail::Pipe *mPipe;
			PoolBase *mPool;
			size_t mBufferIndex;
			const Message *mMessage;
	};

	inline MessageReadHandle::operator const Message *() const
	{
		return mMessage;
	}

	inline const Message *MessageReadHandle::get() const
	{
		return mMessage;
	}

	inline const Message &MessageReadHandle::operator *() const
	{
		return *mMessage;
	}

	inline const Message *MessageReadHandle::operator ->() const
	{
		return mMessage;
	}
}

#endif
