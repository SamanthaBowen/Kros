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

#ifndef Kros_Aux_Media_OutStream_hpp
#define Kros_Aux_Media_OutStream_hpp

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

	//! \brief Output media stream to write to.
	class OutStream
	{
		friend SinkPin;
		friend SourcePin;

		public:
			void Write(Utils::poly_any<Message> message);
		private:
			std::shared_ptr<detail::Pipe> mPipe;

			OutStream(const std::shared_ptr<detail::Pipe> &pipe);
			OutStream(std::shared_ptr<detail::Pipe> &&pipe);
	};
}

#endif
