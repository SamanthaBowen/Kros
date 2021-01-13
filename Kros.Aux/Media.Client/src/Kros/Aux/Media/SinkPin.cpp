#include "SinkPin.hpp"

#include "Node.hpp"
#include "detail/Pipe.hpp"

using namespace std;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::detail;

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
