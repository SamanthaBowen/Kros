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

#ifndef Kros_Core_Runtimes_Native_detail_Channel_hpp
#define Kros_Core_Runtimes_Native_detail_Channel_hpp

#include <memory>
#include <thread>

namespace Kros::Core
{
	class Context;
}

namespace Kros::Core::Native::detail
{
	class LinuxRuntime;

	class Channel
	{
		friend LinuxRuntime;

		public:
			Channel(std::shared_ptr<LinuxRuntime> runtime, int fd);
			~Channel();
		private:
			LinuxRuntime* mRuntime;
			int mFd;
			std::thread mThread;

			Channel();

			void HandleThread(std::shared_ptr<LinuxRuntime> runtime, std::shared_ptr<Context> context);
	};
}

#endif
