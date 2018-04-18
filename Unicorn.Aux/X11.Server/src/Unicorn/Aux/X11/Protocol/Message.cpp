#include "Message.hpp"

using namespace std;
using namespace boost::endian;
using namespace Unicorn::Aux::X11::Protocol;

Message::Message(vector<char> data) :
	mData(move(data))
{
}

void Message::Append(Message message)
{
	mData.insert(mData.end(), message.mData.begin(), message.mData.end());
}
