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

#include "DynamicTee.hpp"

#include "Kros/Aux/Media/Control/EndOfStream.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Nodes;

DynamicTee::DynamicTee() :
	mSink(CreateSinkPin(bind(&DynamicTee::HandleOpenWrite, this, _1)))
{
}

unique_ptr<SourcePin> DynamicTee::CreateSourcePin()
{
	return Node::CreateSourcePin(bind(&DynamicTee::HandleOpenRead, this, _1));
}

void DynamicTee::ConnectImpl(const shared_ptr<SourcePin> &source)
{
	mSink->Connect(source);
}

void DynamicTee::HandleOpenWrite(unique_ptr<InStream> stream)
{
	mInput = move(stream);
	mInput->SetConsumerForAll(bind(&DynamicTee::Consume, this, _1));
}

void DynamicTee::HandleOpenRead(unique_ptr<OutStream> stream)
{
	scoped_lock lk(mStreamMutexes);

	mOutputs.push_back(move(stream));
}

void DynamicTee::Consume(poly_any<Message> in)
{
	// TODO: This should remove outputs that have broken pipes.

	scoped_lock lk(mStreamMutexes);

	for (const auto &output : mOutputs)
		output->Write(in);
}
