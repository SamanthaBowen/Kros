#ifndef Unicorn_Core_Unit_hpp
#define Unicorn_Core_Unit_hpp

#include <memory>
#include <unordered_set>

namespace Unicorn
{
namespace Core
{
	class Runtime;

	class Unit
	{
		private:
			std::unordered_set<std::shared_ptr<Runtime>> mRuntimes;

		// HACK: Should be private.
		public:
			Unit(std::unordered_set<std::shared_ptr<Runtime>> &&runtimes);

			void Start();
	};
}
}

#include "Runtime.hpp"

#endif
