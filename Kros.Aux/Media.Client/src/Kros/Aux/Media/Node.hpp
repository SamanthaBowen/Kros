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

#ifndef Kros_Aux_Media_Node_hpp
#define Kros_Aux_Media_Node_hpp

#include <functional>
#include <memory>

#include "SinkPin.hpp"
#include "SourcePin.hpp"

namespace Kros::Aux::Media
{
	//! \brief Represents a piece of the media stream pipeline with some number of SinkPins and SourcePins.
	class Node :
		public std::enable_shared_from_this<Node>
	{
		public:
			virtual ~Node() = default;
		protected:
			//! \param openHandler The function object to invoke when a stream to the sink pin has been opened.
			std::unique_ptr<SinkPin> CreateSinkPin(std::function<void (std::unique_ptr<InStream>)> openHandler);

			//! \param openHandler The function object to invoke when a stream from the source pin has been opened.
			std::unique_ptr<SourcePin> CreateSourcePin(std::function<void (std::unique_ptr<OutStream>)> openHandler);
	};
}

#endif
