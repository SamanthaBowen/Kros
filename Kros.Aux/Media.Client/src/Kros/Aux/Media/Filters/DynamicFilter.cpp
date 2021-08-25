#include "DynamicFilter.hpp"

#include "Kros/Aux/Media/Control/EndOfStream.hpp"

using namespace std;

using namespace Kros::Utils;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Control;
using namespace Kros::Aux::Media::Filters;

DynamicFilter::DynamicFilter()
{
}

void DynamicFilter::HandleOpen(unique_ptr<InStream> input, unique_ptr<OutStream> output)
{
	mOutput = move(output);

	input->SetConsumerForAll
	(
		[this](auto message)
		{
			Consume(move(message));
		}
	);
}

void DynamicFilter::SetFilter(unique_ptr<Filter> filter)
{
	unique_lock lk { mFilterMutex };

	mFilter = move(filter);

	if (mFilter)
	{
		mFilterOutput = mFilter->GetSourcePin()->Open();

		mFilterOutput->SetConsumerForAll
		(
			[this](auto message)
			{
				mOutput->Write(move(message));
			}
		);

		mFilterInput = mFilter->GetSinkPin()->Open();

		if (mFormatChangeLatest)
			mFilterInput->Write(*mFormatChangeLatest);
	}
}

void DynamicFilter::Consume(poly_any<Message> message)
{
	unique_lock lk { mFilterMutex };

	if (const auto formatChange = dynamic_cast<const FormatChange *>(&*message))
		mFormatChangeLatest = *formatChange;

	if (mFilterInput)
		mFilterInput->Write(move(message));
	else
		mOutput->Write(move(message));
}
