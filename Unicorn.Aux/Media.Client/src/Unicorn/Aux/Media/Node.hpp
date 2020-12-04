#ifndef Unicorn_Aux_Media_Node_hpp
#define Unicorn_Aux_Media_Node_hpp

#include <functional>
#include <memory>

#include "SinkPin.hpp"
#include "SourcePin.hpp"

namespace Unicorn::Aux::Media
{
	//! \brief Represents a piece of the media stream pipeline with some number of SinkPins and SourcePins.
	class Node :
		public std::enable_shared_from_this<Node>
	{
		public:
			virtual ~Node() = default;
		protected:
			//! \param openHandler The function object to invoke when a stream to the sink pin has been opened.
			std::unique_ptr<SinkPin> CreateSinkPin(std::function<void (std::unique_ptr<InStream>)> openHandler);

			//! \param openHandler The function object to invoke when a stream from the source pin has been opened.
			std::unique_ptr<SourcePin> CreateSourcePin(std::function<void (std::unique_ptr<OutStream>)> openHandler);
	};
}

#endif
