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
