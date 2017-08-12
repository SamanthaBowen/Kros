#ifndef Unicorn_Core_Native_NativeRuntime_hpp
#define Unicorn_Core_Native_NativeRuntime_hpp

#include <vector>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
namespace Native
{
	class NativeRuntime
	{
		public:
			NativeRuntime(Utils::Text::utf8 &&executablePath, std::vector<Utils::Text::utf8> &&args, std::vector<Utils::Text::utf8> &&environment);
			~NativeRuntime();
		private:
			using fd_t = int;

			// TODO: NativeModule
			fd_t mExecutableFd;
			std::vector<Utils::Text::utf8> mArgs;
			std::vector<Utils::Text::utf8> mEnvironment;

			// TODO: Bidirectional Pipe?
			// TODO: One Pipe Per Thread... Track POSIX clone()s?
			fd_t mFromRt;
			fd_t mToRt;

		// HACK: Should be private.
		public:
			void Start();
	};
}
}
}

#endif
