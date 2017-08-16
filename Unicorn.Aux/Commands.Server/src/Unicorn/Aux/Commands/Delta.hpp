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

			virtual std::shared_ptr<const Command> GetForward() const = 0;
			virtual std::shared_ptr<const Command> GetReverse() const = 0;
	};
}
}
}

#include "Command.hpp"

#endif
