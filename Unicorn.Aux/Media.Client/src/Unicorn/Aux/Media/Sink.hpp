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
			SinkPin *GetPin();
			
			void Connect(SourcePin &source);
		protected:
			Sink();
		private:
			std::unique_ptr<SinkPin> mPin;

			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) = 0;
	};

	inline SinkPin *Sink::GetPin()
	{
		return mPin.get();
	}

	inline void Sink::Connect(SourcePin &source)
	{
		GetPin()->Connect(source);
	}
}

#endif
