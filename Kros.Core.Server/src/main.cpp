#include <iostream>

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

#include "Kros/Core/System.hpp"
#include "Kros/Core/detail/TestDomain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Applications/Application.hpp"
#include "Kros/Core/Runtimes/Native/GnuLinuxRuntimeSetup.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;
using namespace Kros::Core::Intents;
using namespace Kros::Core::Native;
using namespace Kros::Utils::Text;

namespace
{
	Id MakeId(utf8_view domain, utf8_view path)
	{
		static const auto nil = boost::uuids::nil_generator()();
		
		return Id { nil, domain + utf8(".") + path };
	}
	
	ManagedModuleReference MakeModuleReference(utf8_view domain, utf8_view path, Version version)
	{
		return ManagedModuleReference { MakeId(domain, path), move(version), ManagedModuleVariant::Any };
	}
}

int main(int argc, char** argv, char* envp[])
{
	shared_ptr<System> system = make_shared<System>(ActivateSystemIntent());
	shared_ptr<TestDomain> domain = make_shared<TestDomain>(system);

	//GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("org.mesa3d", "mesa.demos.glxgears", Version()) };
	//GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("org.gnu", "coreutils.echo", Version()) };
	GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("dev.kros", "Kros.TestApps.Cli-Context", Version(0, ReleaseStage::Alpha)) };

	runtimeSetup.WorkingDirectory = "/home/samantha";

	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "libc", Version(2, 2, 5)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "libc.libm", Version(2, 2, 5)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "gcc.libgcc_s", Version(11, 2, 0)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "gcc.libstdc++", Version(12, 1, 0)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.unicode", "icu.data", Version(76, 1)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.unicode", "icu.uc", Version(76, 1)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.unicode", "icu.i18n", Version(76, 1)));
	runtimeSetup.Libraries.insert(MakeModuleReference("dev.kros", "Kros.Utils", Version(0, ReleaseStage::Alpha)));
	runtimeSetup.Libraries.insert(MakeModuleReference("dev.kros", "Kros.Core", Version(0, ReleaseStage::Alpha)));
	//runtimeSetup.Libraries.insert(MakeModuleReference("org.freedesktop", "glvnd.gl", Version(1, 4, 0)));
	//runtimeSetup.Libraries.insert(MakeModuleReference("org.freedesktop", "x11", Version(1, 7, 3, 1)));

	//runtimeSetup.Arguments.push_back("glxgears");
	runtimeSetup.Arguments.push_back("Kros.TestApps.Cli-Context");
	//runtimeSetup.Arguments.push_back("echo");
	//runtimeSetup.Arguments.push_back("Hello!");

	for (char** environmentVarIter = envp; *environmentVarIter != nullptr; ++environmentVarIter)
		runtimeSetup.EnvironmentArguments.push_back(*environmentVarIter);

	shared_ptr<Application> application = make_shared<Application>(move(runtimeSetup));
	cout << "Server: Staring Runtime" << endl;
	shared_ptr<AppInstance> appInstance = domain->CreateAppInstance(application);
	appInstance->GetInitialRuntime()->GetStopReason().get();
	cout << "Server: Runtime Stopped" << endl;

	return EXIT_SUCCESS;
}
