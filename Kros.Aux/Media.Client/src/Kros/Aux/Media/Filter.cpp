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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "Filter.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Aux::Media;

Filter::Filter() :
	mSink(CreateSinkPin(bind(&Filter::HandleOpenWrite, this, _1))),
	mSource(CreateSourcePin(bind(&Filter::HandleOpenRead, this, _1)))
{
}

void Filter::HandleOpenWrite(unique_ptr<InStream> stream)
{
	mInput = move(stream);
	TryHandleOpen();
}

void Filter::HandleOpenRead(unique_ptr<OutStream> stream)
{
	mOutput = move(stream);
	TryHandleOpen();
}

void Filter::TryHandleOpen()
{
	if (mInput and mOutput)
		HandleOpen(move(mInput), move(mOutput));
}
