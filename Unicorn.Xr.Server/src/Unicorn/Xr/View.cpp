#include "View.hpp"

using namespace std;
using namespace Unicorn::Xr;

View::~View()
{
	mViewer->RemoveView(this);
}
