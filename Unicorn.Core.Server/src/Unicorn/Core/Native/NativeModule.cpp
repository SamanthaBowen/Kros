#include "NativeModule.hpp"

#include <fcntl.h>
#include <Unicorn/Utils/Posix/PosixError.hpp>

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Native;

NativeModule::NativeModule(const Id &id, bool isExecutable, const utf8 &payloadPath) :
	Module(id),
	mIsExecutable(isExecutable),
	mPayloadFd(check(open(payloadPath.c_str(), O_RDONLY | O_CLOEXEC)))
{
}

NativeModule::~NativeModule()
{
	check(close(mPayloadFd));

	// TODO: Catch excetpion and log.
}
