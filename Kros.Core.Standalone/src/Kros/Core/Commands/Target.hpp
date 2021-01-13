#ifndef Unicorn_Core_Commands_Target_hpp
#define Unicorn_Core_Commands_Target_hpp

namespace Unicorn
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
