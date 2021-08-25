#ifndef Kros_Aux_Media_Filters_DynamicFilter_hpp
#define Kros_Aux_Media_Filters_DynamicFilter_hpp

#include <mutex>

#include "Kros/Aux/Media/Filter.hpp"
#include "Kros/Aux/Media/StreamFormat.hpp"
#include "Kros/Aux/Media/Control/FormatChange.hpp"

namespace Kros::Aux::Media::Filters
{
	class DynamicFilter :
		public Filter
	{
		public:
			DynamicFilter();

			void SetFilter(std::unique_ptr<Filter> filter);
		private:
			std::mutex mFilterMutex;
			std::optional<Control::FormatChange> mFormatChangeLatest;
			std::unique_ptr<Filter> mFilter;
			std::unique_ptr<OutStream> mFilterInput;
			std::unique_ptr<InStream> mFilterOutput;
			std::unique_ptr<OutStream> mOutput;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) override final;
			void Consume(Utils::poly_any<Message> message);
	};
}

#endif
