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

#ifndef Kros_Aux_Media_Sinks_NullSink_hpp
#define Kros_Aux_Media_Sinks_NullSink_hpp

#include "Kros/Aux/Media/Sink.hpp"

namespace Kros::Aux::Media::Sinks
{
	//! \brief A Sink that discards all received Messages.
	class NullSink final :
		public Sink
	{
		private:
			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) override final;
	};

	inline void NullSink::HandleOpenWrite(std::unique_ptr<InStream> stream)
	{
		stream->SetConsumerForAll([](auto &&) {});
	}
}

#endif
