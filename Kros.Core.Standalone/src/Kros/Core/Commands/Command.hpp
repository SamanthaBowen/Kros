#ifndef Kros_Core_Commands_Command_hpp
#define Kros_Core_Commands_Command_hpp

#include <memory>

namespace Kros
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

inline bool Kros::Core::Commands::Command::Execute(Kros::Aux::Commands::Target &target) const
{
	return target.TryIssueCommand(*this);
}

#endif
