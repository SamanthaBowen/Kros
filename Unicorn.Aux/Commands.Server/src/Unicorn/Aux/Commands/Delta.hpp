#ifndef Unicorn_Aux_Commands_Delta_hpp
#define Unicorn_Aux_Commands_Delta_hpp

#include <memory>

namespace Unicorn
{
namespace Aux
{
namespace Commands
{
	class Command;

	class Delta
	{
		public:
			virtual ~Delta() = default;

			virtual void Apply() = 0;
			virtual void Unapply() = 0;
	};
}
}
}

#include "Command.hpp"

#endif
