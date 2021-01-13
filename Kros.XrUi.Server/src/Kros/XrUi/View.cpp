#include "View.hpp"

using namespace std;
using namespace Kros::XrUi;

View::~View()
{
	mViewer->RemoveView(this);
}
