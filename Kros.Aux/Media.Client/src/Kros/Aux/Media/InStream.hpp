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

#ifndef Kros_Aux_Media_InStream_hpp
#define Kros_Aux_Media_InStream_hpp

#include <functional>
#include <Kros/Utils/move_only_function.hpp>
#include <Kros/Utils/Poly/poly_any.hpp>

#include "Message.hpp"

namespace Kros::Aux::Media
{
	class SinkPin;
	class SourcePin;

	namespace detail
	{
		class Pipe;
	}

	//! \brief Input media stream to read from.
	class InStream
	{
		friend SinkPin;
		friend SourcePin;

		public:
			Utils::poly_any<Message> Read();
			void SetConsumerForAll(Utils::move_only_function<void (Utils::poly_any<Message>)> consumerForAll);
		private:
			std::shared_ptr<detail::Pipe> mPipe;

			InStream(const std::shared_ptr<detail::Pipe> &pipe);
			InStream(std::shared_ptr<detail::Pipe> &&pipe);
	};
}

#endif
