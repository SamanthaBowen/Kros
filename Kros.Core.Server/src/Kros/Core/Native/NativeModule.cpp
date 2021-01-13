#include "NativeModule.hpp"

#include <fcntl.h>
#include <Kros/Utils/Posix/PosixError.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Posix;
using namespace Kros::Utils::Text;

using namespace Kros::Core::Native;

NativeModule::NativeModule(const Id &id, bool isExecutable, const utf8 &payloadPath) :
	Module(id),
	mIsExecutable(isExecutable),
	mPayloadFd(check(open(payloadPath.c_str(), O_RDONLY | O_CLOEXEC)))
{
}

NativeModule::~NativeModule()
{
	check(close(mPayloadFd));

	// TODO: Catch exception and log.
}
