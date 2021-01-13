#ifndef Unicorn_Aux_Media_SourcePin_hpp
#define Unicorn_Aux_Media_SourcePin_hpp

#include <functional>
#include <memory>

#include "InStream.hpp"
#include "OutStream.hpp"

namespace Unicorn::Aux::Media
{
	class Node;
	class SinkPin;

	//! \brief A pin of a Node that sents Messages to a connected SinkPin.
	class SourcePin
	{
		friend Node;
		friend SinkPin;

		public:
			std::unique_ptr<InStream> Open();
			void Connect(const std::shared_ptr<SinkPin> &sink);
		private:
			Node *mNode;
			std::function<void (std::unique_ptr<OutStream>)> mOpenHandler;

			SourcePin(Node *node, std::function<void (std::unique_ptr<OutStream>)> openHandler);

			std::unique_ptr<InStream> CreateInput(std::shared_ptr<detail::Pipe> pipe);
	};
}

#endif
