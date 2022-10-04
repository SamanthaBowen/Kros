#ifndef Kros_Core_detail_Signals_hpp
#define Kros_Core_detail_Signals_hpp

#include <boost/signals2/signal.hpp>
#include <signal.h>

namespace Kros::Core::detail
{
	class Signals
	{
		public:
			using Event = boost::signals2::signal<void (int signal, siginfo_t* info, ucontext_t* ucontext)>;
			
			static Event& Override(int signal);
			static void Ignore(int signal);
			static void Restore(int signal);
	};
};

#endif
