#ifndef Unicorn_Aux_Media_OutStream_hpp
#define Unicorn_Aux_Media_OutStream_hpp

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

	//! \brief Output media stream to write to.
	class OutStream
	{
		friend SinkPin;
		friend SourcePin;

		public:
			void Write(Utils::poly_any<Message> message);
		private:
			std::shared_ptr<detail::Pipe> mPipe;

			OutStream(const std::shared_ptr<detail::Pipe> &pipe);
			OutStream(std::shared_ptr<detail::Pipe> &&pipe);
	};
}

#endif
