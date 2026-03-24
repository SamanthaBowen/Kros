/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
