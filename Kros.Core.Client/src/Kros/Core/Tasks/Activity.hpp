#ifndef Kros_Core_Tasks_Activity_hpp
#define Kros_Core_Tasks_Activity_hpp

#include "Task.hpp"

namespace Kros::Core
{
	namespace detail
	{
		template <typename T> class OpaqueClassAdaptorImpl;
		template <typename T> class Derived;
	}

	class Activity :
		public virtual Task
	{
		friend detail::OpaqueClassAdaptorImpl<Activity>;
		friend detail::Derived<Activity>;

		public:
			using direct_bases = std::tuple<Task>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();
		protected:
			Activity(OpaqueAccess access);
	};
};

#endif
