#ifndef Unicorn_Core_Commands_Command_hpp
#define Unicorn_Core_Commands_Command_hpp

#include <memory>

namespace Unicorn
{
namespace Core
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

inline bool Unicorn::Core::Commands::Command::Execute(Unicorn::Aux::Commands::Target &target) const
{
	return target.TryIssueCommand(*this);
}

#endif
