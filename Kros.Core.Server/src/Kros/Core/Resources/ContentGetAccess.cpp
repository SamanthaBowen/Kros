#include "ContentGetAccess.hpp"

using namespace std;
using namespace Kros::Core;

ContentGetAccess::ContentGetAccess(ContentInfo info, shared_ptr<istream> stream) :
	mInfo(move(info)),
	mStream(move(stream))
{
}

shared_ptr<istream> ContentGetAccess::GetStream()
{
	return mStream;
}
