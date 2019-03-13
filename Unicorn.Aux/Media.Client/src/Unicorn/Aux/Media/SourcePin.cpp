#include "SourcePin.hpp"

#include "Node.hpp"
#include "detail/Pipe.hpp"

using namespace std;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::detail;

SourcePin::SourcePin(Node *node, function<void (unique_ptr<OutStream>)> openHandler) :
	mNode(node),
	mOpenHandler(openHandler)
{
}

unique_ptr<InStream> SourcePin::CreateInput(shared_ptr<Pipe> pipe)
{
	auto input = unique_ptr<InStream>(new InStream(move(pipe)));
	input->mOwnedSource = mNode->weak_from_this().lock();

	return input;
}

unique_ptr<InStream> SourcePin::Open()
{
	auto pipe = make_shared<Pipe>();

	mOpenHandler(unique_ptr<OutStream>(new OutStream(pipe)));
	return CreateInput(move(pipe));
}

void SourcePin::Connect(SinkPin &sink)
{
	auto pipe = make_shared<Pipe>();

	mOpenHandler(sink.CreateOutput(pipe));
	sink.mOpenHandler(CreateInput(move(pipe)));
}
