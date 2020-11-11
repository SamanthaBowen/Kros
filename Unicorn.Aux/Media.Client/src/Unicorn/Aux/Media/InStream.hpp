#ifndef Unicorn_Aux_Media_InStream_hpp
#define Unicorn_Aux_Media_InStream_hpp

#include <functional>
#include <Unicorn/Utils/move_only_function.hpp>
#include <Unicorn/Utils/Poly/poly_any.hpp>

#include "Message.hpp"

namespace Unicorn::Aux::Media
{
	class SinkPin;
	class SourcePin;

	namespace detail
	{
		class Pipe;
	}

	//! \brief Input media stream to read from.
	class InStream
	{
		friend SinkPin;
		friend SourcePin;

		public:
			Utils::poly_any<Message> Read();
			void SetConsumerForAll(Utils::move_only_function<void (Utils::poly_any<Message>)> consumerForAll);
		private:
			std::shared_ptr<detail::Pipe> mPipe;

			InStream(const std::shared_ptr<detail::Pipe> &pipe);
			InStream(std::shared_ptr<detail::Pipe> &&pipe);
	};
}

#endif
