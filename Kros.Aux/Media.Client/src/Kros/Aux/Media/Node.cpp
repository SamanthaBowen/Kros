#include "Node.hpp"

using namespace std;
using namespace Unicorn::Aux::Media;

unique_ptr<SinkPin> Node::CreateSinkPin(function<void (unique_ptr<InStream>)> openHandler)
{
	return unique_ptr<SinkPin>(new SinkPin(this, move(openHandler)));
}

unique_ptr<SourcePin> Node::CreateSourcePin(function<void (unique_ptr<OutStream>)> openHandler)
{
	return unique_ptr<SourcePin>(new SourcePin(this, move(openHandler)));
}
