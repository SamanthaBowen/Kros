#ifndef Kros_Core_Commands_Target_hpp
#define Kros_Core_Commands_Target_hpp

namespace Kros
{
namespace Core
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

#endif
