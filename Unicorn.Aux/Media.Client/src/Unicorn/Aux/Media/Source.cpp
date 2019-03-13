#define BOOST_BIND_NO_PLACEHOLDERS

#include "Source.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Aux::Media;

Source::Source() :
	mPin(CreateSourcePin(bind(&Source::HandleOpenRead, this, _1)))
{
}
