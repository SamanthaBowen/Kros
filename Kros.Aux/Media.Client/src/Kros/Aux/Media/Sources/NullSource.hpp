#ifndef Kros_Aux_Media_Sources_NullSource_hpp
#define Kros_Aux_Media_Sources_NullSource_hpp

#include "Kros/Aux/Media/Source.hpp"

namespace Kros::Aux::Media::Sources
{
	class NullSource :
		public Source
	{
		private:
			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) override final;
	};
}

#endif
