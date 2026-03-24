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

#include "SinkPin.hpp"

#include "Node.hpp"
#include "detail/Pipe.hpp"

using namespace std;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::detail;

SinkPin::SinkPin(Node *node, function<void (unique_ptr<InStream>)> openHandler) :
	mNode(node),
	mOpenHandler(move(openHandler))
{
}

unique_ptr<OutStream> SinkPin::CreateOutput(shared_ptr<Pipe> pipe)
{
	pipe->mOwnedSink = mNode->weak_from_this().lock();
	
	return unique_ptr<OutStream>(new OutStream(move(pipe)));
}

unique_ptr<OutStream> SinkPin::Open()
{
	auto pipe = make_shared<Pipe>();
	pipe->mOwnedSink = mNode->weak_from_this().lock();

	mOpenHandler(unique_ptr<InStream>(new InStream(pipe)));
	return CreateOutput(move(pipe));
}

void SinkPin::Connect(const shared_ptr<SourcePin> &source)
{
	auto pipe = make_shared<Pipe>();

	mOpenHandler(source->CreateInput(pipe));
	source->mOpenHandler(CreateOutput(move(pipe)));
}
