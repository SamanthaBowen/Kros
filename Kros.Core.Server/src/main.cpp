#include <iostream>

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

#include "Kros/Core/System.hpp"
#include "Kros/Core/detail/TestContext.hpp"
#include "Kros/Core/detail/TestDomain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Runtimes/Native/detail/GnuLinuxRuntime.hpp"
#include "Kros/Core/Runtimes/Native/detail/GnuLinuxRuntimeSetup.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;
using namespace Kros::Core::Native::detail;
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
	shared_ptr<System> system = make_shared<System>();
	shared_ptr<TestDomain> domain = make_shared<TestDomain>(system);
	shared_ptr<AppInstance> appInstance = make_shared<AppInstance>(domain);
	shared_ptr<TestContext> context = make_shared<TestContext>(appInstance);
	Context::SetCurrent(context);

	//GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("org.mesa3d", "mesa.demos.glxgears", Version()) };
	//GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("org.gnu", "coreutils.echo", Version()) };
	GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("dev.kros", "Kros.Core.Client", Version(0, ReleaseStage::Alpha)) };

	runtimeSetup.WorkingDirectory = "/home/samantha";

	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "libc", Version(2, 2, 5)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "libc.libm", Version(2, 2, 5)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "gcc.libgcc_s", Version(11, 2, 0)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.gnu", "gcc.libstdc++", Version(12, 1, 0)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.unicode", "icu.data", Version(71, 1)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.unicode", "icu.uc", Version(71, 1)));
	runtimeSetup.Libraries.insert(MakeModuleReference("org.unicode", "icu.i18n", Version(71, 1)));
	runtimeSetup.Libraries.insert(MakeModuleReference("dev.kros", "Kros.Utils", Version(0, ReleaseStage::Alpha)));
	//runtimeSetup.Libraries.insert(MakeModuleReference("org.freedesktop", "glvnd.gl", Version(1, 4, 0)));
	//runtimeSetup.Libraries.insert(MakeModuleReference("org.freedesktop", "x11", Version(1, 7, 3, 1)));

	//runtimeSetup.Arguments.push_back("glxgears");
	runtimeSetup.Arguments.push_back("Kros.Core.Client");
	//runtimeSetup.Arguments.push_back("echo");
	//runtimeSetup.Arguments.push_back("Hello!");

	for (char** environmentVarIter = envp; *environmentVarIter != nullptr; ++environmentVarIter)
		runtimeSetup.EnvironmentArguments.push_back(*environmentVarIter);

	cout << "Staring Runtime" << endl;
	GnuLinuxRuntime::Create(move(runtimeSetup))->GetStopReason().get();
	cout << "Runtime Stopped" << endl;

	return EXIT_SUCCESS;
}
