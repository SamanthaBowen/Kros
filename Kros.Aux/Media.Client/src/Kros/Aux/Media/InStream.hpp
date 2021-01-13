#ifndef Kros_Aux_Media_InStream_hpp
#define Kros_Aux_Media_InStream_hpp

#include <functional>
#include <Kros/Utils/move_only_function.hpp>
#include <Kros/Utils/Poly/poly_any.hpp>

#include "Message.hpp"

namespace Kros::Aux::Media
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
