#define BOOST_BIND_NO_PLACEHOLDERS

#include "Sink.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Aux::Media;

Sink::Sink() :
	mPin(CreateSinkPin(bind(&Sink::HandleOpenWrite, this, _1)))
{
}
