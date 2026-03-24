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

#include "InStream.hpp"

#include "detail/Pipe.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;

InStream::InStream(const shared_ptr<detail::Pipe> &pipe) :
	mPipe(pipe)
{
}

InStream::InStream(shared_ptr<detail::Pipe> &&pipe) :
	mPipe(move(pipe))
{
}

poly_any<Message> InStream::Read()
{
	return mPipe->Read();
}

void InStream::SetConsumerForAll(move_only_function<void (poly_any<Message>)> consumerForAll)
{
	mPipe->SetConsumerForAll(move(consumerForAll));
}
