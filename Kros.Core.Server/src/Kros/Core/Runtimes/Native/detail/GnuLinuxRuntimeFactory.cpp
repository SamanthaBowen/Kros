#include "GnuLinuxRuntimeFactory.hpp"

#include "Kros/Core/Runtimes/Native/GnuLinuxRuntimeSetup.hpp"
#include "GnuLinuxRuntimeManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

GnuLinuxRuntimeFactory::GnuLinuxRuntimeFactory() :
	RuntimeFactory({ SymbolicTraits<GnuLinuxRuntimeSetup>::GetType() }),
	mManager(GnuLinuxRuntimeManager::GetInstance())
{
}

GnuLinuxRuntimeFactory::~GnuLinuxRuntimeFactory()
{
}

shared_ptr<Runtime> GnuLinuxRuntimeFactory::CreateRuntimeImpl(const RuntimeSetup& obj)
{
	return mManager->CreateRuntime(dynamic_cast<const GnuLinuxRuntimeSetup &>(obj));
}
