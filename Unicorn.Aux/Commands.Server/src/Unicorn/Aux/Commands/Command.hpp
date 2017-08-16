#ifndef Unicorn_Aux_Commands_Command_hpp
#define Unicorn_Aux_Commands_Command_hpp

#include <memory>

namespace Unicorn
{
namespace Aux
{
namespace Commands
{
	class Delta;

	class Command
	{
		public:
			virtual ~Command() = default;

			virtual std::shared_ptr<Delta> Execute() const = 0;
	};
}
}
}

#include "Delta.hpp"

#endif
