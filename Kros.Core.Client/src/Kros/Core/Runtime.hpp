#ifndef Kros_Core_Runtime_hpp
#define Kros_Core_Runtime_hpp

#include <memory>

#include "Context.hpp"

namespace Kros
{
namespace Core
{
	class Runtime :
		public Context
	{
		public:
			static std::shared_ptr<Runtime> GetCurrent();
	};
}
}

#endif
