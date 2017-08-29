#ifndef Unicorn_Aux_Commands_Command_hpp
#define Unicorn_Aux_Commands_Command_hpp

#include <memory>

namespace Unicorn
{
namespace Aux
{
namespace Commands
{
	class Target;

	class Command
	{
		public:
			virtual ~Command() = default;

			bool Execute(Target &target) const;
	};
}
}
}

#include "Target.hpp"

inline bool Unicorn::Aux::Commands::Command::Execute(Unicorn::Aux::Commands::Target &target) const
{
	return target.TryIssueCommand(*this);
}

#endif
