#ifndef Unicorn_Aux_Media_Sink_hpp
#define Unicorn_Aux_Media_Sink_hpp

#include <memory>

#include "Node.hpp"

namespace Unicorn::Aux::Media
{
	class Sink :
		public Node
	{
		public:
			std::shared_ptr<SinkPin> GetPin();
			
			void Connect(SourcePin &source);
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

	inline void Sink::Connect(SourcePin &source)
	{
		GetPin()->Connect(source);
	}
	
	inline void Sink::Connect(const std::shared_ptr<SourcePin> &source)
	{
		return Connect(*source);
	}
}

#endif
