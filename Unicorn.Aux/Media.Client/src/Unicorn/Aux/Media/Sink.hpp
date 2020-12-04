#ifndef Unicorn_Aux_Media_Sink_hpp
#define Unicorn_Aux_Media_Sink_hpp

#include <memory>

#include "Node.hpp"

namespace Unicorn::Aux::Media
{
	//! A Node with only one SinkPin.
	class Sink :
		public Node
	{
		public:
			std::shared_ptr<SinkPin> GetPin();
			
			//! \brief Connect a source to the pin.
			void Connect(const std::shared_ptr<SourcePin> &source);
		protected:
			Sink();
		private:
			std::unique_ptr<SinkPin> mPin;

			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) = 0;
	};

	inline std::shared_ptr<SinkPin> Sink::GetPin()
	{
		// aliasing shared pointer constructor
		return std::shared_ptr<SinkPin>(weak_from_this().lock(), mPin.get());
	}

	inline void Sink::Connect(const std::shared_ptr<SourcePin> &source)
	{
		GetPin()->Connect(source);
	}
}

#endif
