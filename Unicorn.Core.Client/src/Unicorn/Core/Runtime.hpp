#ifndef Unicorn_Core_Runtime_hpp
#define Unicorn_Core_Runtime_hpp

#include <memory>

#include "Context.hpp"

namespace Unicorn
{
namespace Core
{
	class Runtime :
		public Context
	{
		public:
			static const std::shared_ptr<Runtime> &Current;
	};
}
}

#endif
