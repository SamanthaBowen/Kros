#include "Filter.hpp"

using namespace std;
using namespace Unicorn::Aux::Media;

void Filter::HandleOpenWrite(std::unique_ptr<InStream> stream)
{
	if (mInput)
		throw logic_error("Filter already has input.");

	mInput = move(stream);
	TryOpen();
}

void Filter::HandleOpenRead(std::unique_ptr<OutStream> stream)
{
	if (mOutput)
		throw logic_error("Filter already has output.");

	mOutput = move(stream);
	TryOpen();
}

void Filter::TryOpen()
{
	if (mInput and mOutput)
		HandleOpen(move(mInput), move(mOutput));
}
