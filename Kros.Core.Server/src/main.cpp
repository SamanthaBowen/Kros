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

#include <iostream>

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

#include "Kros/Core/System.hpp"
#include "Kros/Core/detail/ContextScope.hpp"
#include "Kros/Core/detail/TestDomain.hpp"
#include "Kros/Core/detail/TestSession.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Applications/Application.hpp"
#include "Kros/Core/Runtimes/Native/GnuLinuxRuntimeSetup.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;
using namespace Kros::Core::Intents;
using namespace Kros::Core::Native;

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

	shared_ptr<Application> LoadTestApp
	(
		string_view testAppName,
		unordered_set<TaskClass> taskClasses,
		unordered_set<Symbol> instanceNamedOpaqueProcFuncSymbols,
		char* envp[]
	)
	{
		//GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("org.mesa3d", "mesa.demos.glxgears", Version()) };
		//GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("org.gnu", "coreutils.echo", Version()) };
		GnuLinuxRuntimeSetup runtimeSetup { MakeModuleReference("dev.kros", "Kros.TestApps." + testAppName, Version(0, ReleaseStage::Alpha)) };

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
		runtimeSetup.Arguments.push_back("Kros.TestApps." + testAppName);
		//runtimeSetup.Arguments.push_back("echo");
		//runtimeSetup.Arguments.push_back("Hello!");

		for (char** environmentVarIter = envp; *environmentVarIter != nullptr; ++environmentVarIter)
			runtimeSetup.EnvironmentArguments.push_back(*environmentVarIter);

		return
			make_shared<Application>(move(taskClasses), move(instanceNamedOpaqueProcFuncSymbols), move(runtimeSetup));
	}
}

int main(int argc, char** argv, char* envp[])
{
	shared_ptr<System> system = make_shared<System>(ActivateSystemIntent());
	shared_ptr<TestDomain> domain = make_shared<TestDomain>(system);

	ContextScope ctxSystem { system };

	Interface appInterface { MakeId(u8"dev.kros", u8"Kros.TestApps.Cli-TextActivity"), 1 };
	Symbol appActivityInitializerImplementationSymbol = Subsymbol { appInterface, "InitializerImplementation" };
	shared_ptr<Application> application =
		LoadTestApp
		(
			"Cli-TextActivity",
			{
				TaskClass
				(
					OpaqueClass::Create
					(
						OpaqueClassInfo
						{
							{ { symbols::TaskClass::IntentType::symbol(), IntentType { Intents::GetClasses().View } } },
							{ Activity::symbolic_type() },
							{}
						},
						[&application, appActivityInitializerImplementationSymbol](OpaqueClassPrivate<void> classPrivate) -> OpaqueClassInit
						{
							return
								OpaqueClassInit
								(
									OpaqueProcFunc
									(
										function<Void(OpaqueAccess)>
										(
											[&application, appActivityInitializerImplementationSymbol](OpaqueAccess opaque) -> Void
											{
												return object_cast<Void>(application->GetInstanceNamedOpaqueProcFunc(appActivityInitializerImplementationSymbol).get().ApplyAndInvoke(opaque));
											}
										)
									),
									classPrivate.CreateOpaqueConstructorFunc
									(
										ConstructorInfo(false, true),
										OpaqueProcFunc(static_cast<Void(*)(OpaqueStub)>([](OpaqueStub opaqueStub) -> Void { return Void(); }))
									),
									OpaqueProcFunc(static_cast<Void(*)(OpaqueStub)>([](OpaqueStub opaqueStub) -> Void { return Void(); }))
								);
						}
					)
				)
			},
			{ appActivityInitializerImplementationSymbol },
			envp
		);

	domain->RegisterApplication(application).detach();
	shared_ptr<TestSession> session = make_shared<TestSession>(ActivateSessionIntent());

	ContextScope ctxSession { session };

	session->RunCli();

	/*
	cout << "Server: Staring Runtime" << endl;
	shared_ptr<AppInstance> appInstance = domain->CreateAppInstance(application);
	appInstance->GetInitialRuntime()->GetStopReason().get();
	cout << "Server: Runtime Stopped" << endl;
	*/

	return EXIT_SUCCESS;
}
