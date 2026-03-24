/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
