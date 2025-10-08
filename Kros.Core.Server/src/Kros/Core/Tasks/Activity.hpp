#ifndef Kros_Core_Tasks_Activity_hpp
#define Kros_Core_Tasks_Activity_hpp

#include "Task.hpp"
#include "ActivityIntent.hpp"

namespace Kros::Core
{
	class Activity :
		public Task
	{
		public:
			using direct_bases = std::tuple<Task>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			ActivityIntent GetIntent() const;
		private:
			ActivityIntent mIntent;

			virtual Intent GetIntentImpl() const override;
	};
};

#endif
