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

#include "SourcePin.hpp"

#include "Node.hpp"
#include "detail/Pipe.hpp"

using namespace std;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::detail;

SourcePin::SourcePin(Node *node, function<void (unique_ptr<OutStream>)> openHandler) :
	mNode(node),
	mOpenHandler(openHandler)
{
}

unique_ptr<InStream> SourcePin::CreateInput(shared_ptr<Pipe> pipe)
{
	pipe->mOwnedSource = mNode->weak_from_this().lock();

	return unique_ptr<InStream>(new InStream(move(pipe)));
}

unique_ptr<InStream> SourcePin::Open()
{
	auto pipe = make_shared<Pipe>();
	pipe->mOwnedSource = mNode->weak_from_this().lock();

	mOpenHandler(unique_ptr<OutStream>(new OutStream(pipe)));
	return CreateInput(move(pipe));
}

void SourcePin::Connect(const shared_ptr<SinkPin> &sink)
{
	auto pipe = make_shared<Pipe>();

	mOpenHandler(sink->CreateOutput(pipe));
	sink->mOpenHandler(CreateInput(move(pipe)));
}
