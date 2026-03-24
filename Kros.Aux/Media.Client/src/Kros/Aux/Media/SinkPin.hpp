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

#ifndef Kros_Aux_Media_SinkPin_hpp
#define Kros_Aux_Media_SinkPin_hpp

#include <functional>
#include <memory>

#include "InStream.hpp"
#include "OutStream.hpp"

namespace Kros::Aux::Media
{
	class Node;
	class SourcePin;

	namespace detail
	{
		class Pipe;
	}

	//! \brief A pin of a Node that receives Messages from a connected SourcePin.
	class SinkPin
	{
		friend Node;
		friend SourcePin;

		public:
			std::unique_ptr<OutStream> Open();
			void Connect(const std::shared_ptr<SourcePin> &source);
		private:
			Node *mNode;
			std::function<void (std::unique_ptr<InStream>)> mOpenHandler;

			SinkPin(Node *node, std::function<void (std::unique_ptr<InStream>)> openHandler);

			std::unique_ptr<OutStream> CreateOutput(std::shared_ptr<detail::Pipe> pipe);
	};
}

#endif
