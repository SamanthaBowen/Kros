#ifndef Unicorn_Aux_Media_Source_hpp
#define Unicorn_Aux_Media_Source_hpp

#include <memory>

#include "Node.hpp"

namespace Unicorn::Aux::Media
{
	//! A Node with only one SourcePin.
	class Source :
		public Node
	{
		public:
			std::shared_ptr<SourcePin> GetPin();

			std::unique_ptr<InStream> Open();

			//! \brief Connect a sink to the pin.
			void Connect(const std::shared_ptr<SinkPin> &sink);
		protected:
			Source();
		private:
			std::unique_ptr<SourcePin> mPin;

			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) = 0;
	};

	inline std::shared_ptr<SourcePin> Source::GetPin()
	{
		// aliasing shared pointer constructor
		return std::shared_ptr<SourcePin>(weak_from_this().lock(), mPin.get());
	}

	inline std::unique_ptr<InStream> Source::Open()
	{
		return GetPin()->Open();
	}

	inline void Source::Connect(const std::shared_ptr<SinkPin> &sink)
	{
		return GetPin()->Connect(sink);
	}
}

#endif
