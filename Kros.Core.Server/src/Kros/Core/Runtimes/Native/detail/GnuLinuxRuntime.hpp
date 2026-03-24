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

#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxRuntime_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxRuntime_hpp

#include <atomic>
#include <boost/signals2/connection.hpp>
#include <signal.h>

#include "LinuxRuntime.hpp"

namespace Kros::Core::Native
{
	struct GnuLinuxRuntimeSetup;
}

namespace Kros::Core::Native::detail
{
	class GnuLinuxRuntimeManager;

	class GnuLinuxRuntime :
		public LinuxRuntime
	{
		friend GnuLinuxRuntimeManager;

		public:
			static std::shared_ptr<GnuLinuxRuntime> Create(GnuLinuxRuntimeSetup setup);
		protected:
			virtual StopReason InterpretExitCode(int exitCode) const override final;
		private:
			GnuLinuxRuntime(std::shared_ptr<GnuLinuxRuntimeManager> manager);

			virtual std::shared_ptr<LinuxRuntime> CreateFromFork(pid_t pid) override;
	};
}

#endif
