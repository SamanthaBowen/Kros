#ifndef Unicorn_Aux_Media_Source_hpp
#define Unicorn_Aux_Media_Source_hpp

#include <memory>

#include "Node.hpp"

namespace Unicorn::Aux::Media
{
	class Source :
		public Node
	{
		public:
			SourcePin *GetPin();

			std::unique_ptr<InStream> Open();
			void Connect(SinkPin &sink);
		protected:
			Source();
		private:
			std::unique_ptr<SourcePin> mPin;

			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) = 0;
	};

	inline SourcePin *Source::GetPin()
	{
		return mPin.get();
	}

	inline std::unique_ptr<InStream> Source::Open()
	{
		return GetPin()->Open();
	}

	inline void Source::Connect(SinkPin &sink)
	{
		return GetPin()->Connect(sink);
	}
}

#endif
