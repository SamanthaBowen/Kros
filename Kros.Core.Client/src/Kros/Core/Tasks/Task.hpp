#ifndef Kros_Core_Tasks_Task_hpp
#define Kros_Core_Tasks_Task_hpp

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	namespace detail
	{
		template <typename T> class OpaqueClassAdaptorImpl;
		template <typename T> class Derived;
	}

	class Task :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<Task>;
		friend detail::Derived<Task>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();
		protected:
			Task(OpaqueAccess access);
	};
};

#endif
