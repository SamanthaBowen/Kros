#ifndef Unicorn_Aux_X11_Listener_hpp
#define Unicorn_Aux_X11_Listener_hpp

#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Listener
	{
		public:
			Listener();
			~Listener();

			int GetDisplayNumber();
			void Listen();
		private:
			int mSocketFd;
			Utils::Text::utf8 mSocketPath;
			int mDisplayNumber;
	};
}
}
}

#endif
