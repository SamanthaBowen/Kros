#ifndef Unicorn_Core_Fragment_hpp
#define Unicorn_Core_Fragment_hpp

#include <memory>
#include <unordered_set>

namespace Unicorn
{
namespace Core
{
	class Runtime;

	class Fragment
	{
		private:
			std::unordered_set<std::shared_ptr<Runtime>> mRuntimes;

		// HACK: Should be private.
		public:
			Fragment(std::unordered_set<std::shared_ptr<Runtime>> &&runtimes);

			void Start();
	};
}
}

#include "Runtime.hpp"

#endif
