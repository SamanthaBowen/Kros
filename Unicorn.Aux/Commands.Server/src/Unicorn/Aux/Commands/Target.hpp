#ifndef Unicorn_Aux_Commands_Target_hpp
#define Unicorn_Aux_Commands_Target_hpp

namespace Unicorn
{
namespace Aux
{
namespace Commands
{
	class Command;

	class Target
	{
		public:
			virtual ~Target();

			virtual bool TryIssueCommand(const Command &command) { return false; }
	};
}
}
}

#include "Command.hpp"

#endif
