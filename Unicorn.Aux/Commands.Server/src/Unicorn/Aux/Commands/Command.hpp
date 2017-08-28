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

			void Execute(Target &target) const;
	};
}
}
}

#include "Target.hpp"

inline void Unicorn::Aux::Commands::Command::Execute(Unicorn::Aux::Commands::Target &target) const
{
	target.IssueCommand(*this);
}

#endif
