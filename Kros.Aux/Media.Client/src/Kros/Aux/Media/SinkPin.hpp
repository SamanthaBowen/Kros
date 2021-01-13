#ifndef Unicorn_Aux_Media_SinkPin_hpp
#define Unicorn_Aux_Media_SinkPin_hpp

#include <functional>
#include <memory>

#include "InStream.hpp"
#include "OutStream.hpp"

namespace Unicorn::Aux::Media
{
	class Node;
	class SourcePin;

	namespace detail
	{
		class Pipe;
	}

	//! \brief A pin of a Node that receives Messages from a connected SourcePin.
	class SinkPin
	{
		friend Node;
		friend SourcePin;

		public:
			std::unique_ptr<OutStream> Open();
			void Connect(const std::shared_ptr<SourcePin> &source);
		private:
			Node *mNode;
			std::function<void (std::unique_ptr<InStream>)> mOpenHandler;

			SinkPin(Node *node, std::function<void (std::unique_ptr<InStream>)> openHandler);

			std::unique_ptr<OutStream> CreateOutput(std::shared_ptr<detail::Pipe> pipe);
	};
}

#endif
