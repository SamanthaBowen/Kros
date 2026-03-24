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

#include "TestDomain.hpp"

#include <boost/uuid/nil_generator.hpp>

#include "Kros/Core/Resources/detail/FilesystemContentProvider.hpp"
#include "Kros/Core/Runtimes/LowLevel/Abi.hpp"
#include "Kros/Core/Runtimes/Native/detail/GnuLinuxRuntimeFactory.hpp"

using namespace std;
using namespace cupl;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::LowLevel;
using namespace Kros::Core::detail;

using boost::uuids::uuid;

struct TestDomain::Impl
{
	// Content Providers
	registration<shared_ptr<ContentProvider>> FilesystemContentProvider;

	// Runtime Factories
	registration<shared_ptr<RuntimeFactory>> GnuLinuxRuntimeFactory;

	// Loader
	registration<ManagedModuleId> GnuLinuxLoader;
	
	// Core Runtime
	registration<ManagedModuleId> CStdLib;
	registration<ManagedModuleId> CStdLibMath;
	registration<ManagedModuleId> Pthread;
	registration<ManagedModuleId> Dl;
	registration<ManagedModuleId> GccRuntime;
	registration<ManagedModuleId> GccLibStdCpp;

	// ICU
	registration<ManagedModuleId> IcuData;
	registration<ManagedModuleId> IcuI18n;
	registration<ManagedModuleId> IcuUc;

	// Kros
	registration<ManagedModuleId> KrosUtils;
	registration<ManagedModuleId> KrosCore;

	// Xorg
	registration<ManagedModuleId> XorgXau;
	registration<ManagedModuleId> XorgXdmcp;
	registration<ManagedModuleId> XorgXcb;
	registration<ManagedModuleId> XorgX11;
	
	// GLVND
	registration<ManagedModuleId> GlvndDispatch;
	registration<ManagedModuleId> GlvndOpengl;
	registration<ManagedModuleId> GlvndGlx;
	registration<ManagedModuleId> GlvndOpenglLegacy;
	
	registration<ManagedModuleId> Glu;
	registration<ManagedModuleId> SDL;
	// TODO: SteamApi?

	// GDB Dependancies
	// TODO: registration<ManagedModuleId> GnuReadline;
	// TODO: registration<ManagedModuleId> NcursesWide;
	// TODO: registration<ManagedModuleId> GnuGuile;
	// TODO: registration<ManagedModuleId> Python3;
	// TODO: registration<ManagedModuleId> Expat;
	// TODO: registration<ManagedModuleId> XzLzma;
	// TODO: registration<ManagedModuleId> Mpfr;
	// TODO: registration<ManagedModuleId> Gmp;
	// TODO: registration<ManagedModuleId> GnuSourceHighlight;
	// TODO: registration<ManagedModuleId> ElfutilsDebuginfo;

	// Native Executables
	registration<ManagedModuleId> Echo;
	registration<ManagedModuleId> Glxgears;
	registration<ManagedModuleId> Gdb;

	// Kros Executables
	registration<ManagedModuleId> KrosTestAppsCliContext;
	registration<ManagedModuleId> KrosTestAppsCliTextActivity;
};

namespace
{
	static const RuntimeAbi RuntimeAbi = SystemVAbi { Architecture::X86_64 };
	static const CCpp::CLanguageAbi CLanguageAbi = CCpp::SystemVCLanguageAbi { SystemVAbi { Architecture::X86_64 } };
	static const CCpp::CppLanguageAbi CppLanguageAbi = CCpp::ItaniumCppLanguageAbi { CLanguageAbi };
	
	Id MakeId(utf8_view domain, utf8_view path)
	{
		static const auto nil = boost::uuids::nil_generator()();
		
		return Id { nil, domain + utf8(".") + path };
	}
	
	static const Abi CAbi =
		RuntimeAbi &
		CCpp::CAbi(CLanguageAbi) &
		CCpp::CAbi(CCpp::CStandardLibraryAbi { CLanguageAbi, CCpp::CStandardLibraryId::GnuLibc });
	
	static const Abi CppAbi =
		CAbi &
		CCpp::CppAbi(CppLanguageAbi) &
		CCpp::CppAbi(CCpp::CppStandardLibraryAbi { CppLanguageAbi, CCpp::CppStandardLibraryId::GnuLibstdcpp } );

	template <typename... Deps>
	ManagedModuleInfo MakeCLoaderInfo
	(
		Id id, Version currentVersion, Version oldestCompatibleVersion
	)
	{
		return
			ManagedModuleInfo
			{
				ManagedModuleId { id, currentVersion, CAbi },
				{ ManagedModuleAlias { id, rangeii(move(oldestCompatibleVersion), currentVersion), CAbi } },
				{ }
			};
	}
	
	template <typename... Deps>
	ManagedModuleEntry MakeCLibraryEntry
	(
		uri uri, Id id,
		Version currentVersion, Version oldestCompatibleVersion,
		Deps&&... dependancies
	)
	{
		return
			ManagedModuleEntry
			{
				ManagedModuleInfo
				{
					ManagedModuleId { id, currentVersion, CAbi },
					{ ManagedModuleAlias { id, rangeii(move(oldestCompatibleVersion), currentVersion), CAbi } },
					{ ManagedModuleReference(forward<Deps>(dependancies))... }
				},
				move(uri)
			};
	}

	template <typename... Deps>
	ManagedModuleEntry MakeCppLibraryEntry
	(
		uri uri, Id id,
		Version currentVersion, Version oldestCompatibleVersion,
		Deps&&... dependancies
	)
	{
		return
			ManagedModuleEntry
			{
				ManagedModuleInfo
				{
					ManagedModuleId { id, currentVersion, CppAbi },
					{ ManagedModuleAlias { id, rangeii(move(oldestCompatibleVersion), currentVersion), CppAbi } },
					{ ManagedModuleReference(forward<Deps>(dependancies))... }
				},
				move(uri)
			};
	}

	template <typename... Deps>
	ManagedModuleEntry MakeGnuLibcLibraryEntry
	(
		uri uri, Id id,
		Deps&&... dependancies
	)
	{
		return
			MakeCLibraryEntry
			(
				move(uri),
				move(id), Version(2, 35), Version(2, 2, 5),
				ManagedModuleReference(forward<Deps>(dependancies))...
			);
	}

	template <typename... Deps>
	ManagedModuleEntry MakeIcuLibraryEntry
	(
		uri uri, Id id,
		Deps&&... dependancies
	)
	{
		return
			MakeCLibraryEntry
			(
				move(uri),
				move(id), Version(71, 1), Version(71),
				ManagedModuleReference(forward<Deps>(dependancies))...
			);
	}

	template <typename... Deps>
	ManagedModuleEntry MakeGlvndLibraryEntry
	(
		uri uri, Id id,
		Deps&&... dependancies
	)
	{
		// TODO: what is the real minimum version?
		return
			MakeCLibraryEntry
			(
				move(uri),
				move(id), Version(1, 4, 0), Version(1, 4, 0),
				ManagedModuleReference(forward<Deps>(dependancies))...
			);
	}

	template <typename... Deps>
	ManagedModuleEntry MakeKrosLibraryEntry
	(
		utf8_view moduleName, utf8_view libraryFileName,
		Deps&&... dependancies
	)
	{
		// TODO: what is the real minimum version?
		return
			MakeCppLibraryEntry
			(
				utf8("file:/home/samantha/Common/Local/Krosworld/Development/Kros/build/RelWithDebInfo/") + moduleName + "/" + libraryFileName,
				MakeId(u8"dev.kros", moduleName), Version(0, ReleaseStage::Alpha), Version(0, ReleaseStage::Alpha),
				ManagedModuleReference(forward<Deps>(dependancies))...
			);
	}

	template <typename... Deps>
	ManagedModuleEntry MakeKrosTestAppEntry
	(
		utf8_view testAppName,
		Deps&&... dependancies
	)
	{
		// TODO: what is the real minimum version?
		return
			MakeCppLibraryEntry
			(
				utf8("file:/home/samantha/Common/Local/Krosworld/Development/Kros/build/RelWithDebInfo/Kros.TestApps/") + testAppName + "/Kros.TestApps." + testAppName,
				MakeId(u8"dev.kros", utf8("Kros.TestApps.") + testAppName), Version(0, ReleaseStage::Alpha), Version(0, ReleaseStage::Alpha),
				ManagedModuleReference(forward<Deps>(dependancies))...
			);
	}
	
	template <typename... Deps>
	ManagedModuleEntry MakeExecutableEntry
	(
		uri uri, Id id, Version version,
		Deps&&... dependancies
	)
	{
		return
			MakeCLibraryEntry
			(
				move(uri),
				move(id), move(version), Version(),
				ManagedModuleReference(forward<Deps>(dependancies))...
			);
	}
}

TestDomain::TestDomain(shared_ptr<System> system) :
	// HACK: Just to get this working since Opaque is a virtual base.
	Opaque(Domain::symbolic_type()),
	Domain(move(system)),
	mImpl(make_unique<Impl>())
{
	mImpl->FilesystemContentProvider =
		RegisterContentProvider(make_shared<detail::FilesystemContentProvider>());

	mImpl->GnuLinuxRuntimeFactory =
		RegisterRuntimeFactory(make_shared<Native::detail::GnuLinuxRuntimeFactory>());

	mImpl->GnuLinuxLoader =
		RegisterModuleEntry
		(
			ManagedModuleEntry
			{
				MakeCLoaderInfo
				(
					MakeId(u8"org.gnu", u8"ld-linux"), Version(2, 35), Version(2, 2, 5)
				),
				"file:/usr/lib/ld-linux-x86-64.so.2"
			}
		);
	
	mImpl->CStdLib =
		RegisterModuleEntry
		(
			MakeGnuLibcLibraryEntry("file:/usr/lib/libc.so.6", MakeId(u8"org.gnu", u8"libc"))
		);
	mImpl->CStdLibMath =
		RegisterModuleEntry
		(
			MakeGnuLibcLibraryEntry
			(
				"file:/usr/lib/libm.so.6", MakeId(u8"org.gnu", u8"libc.libm"),
				mImpl->CStdLib.get_key()
			)
		);
	mImpl->Pthread =
		RegisterModuleEntry
		(
			MakeGnuLibcLibraryEntry
			(
				"file:/usr/lib/libpthread.so.0", MakeId(u8"org.gnu", u8"libc.libpthread"),
				mImpl->CStdLib.get_key()
			)
		);
	mImpl->Dl =
		RegisterModuleEntry
		(
			MakeGnuLibcLibraryEntry
			(
				"file:/usr/lib/libdl.so.2", MakeId(u8"org.gnu", u8"libc.libdl"),
				mImpl->CStdLib.get_key()
			)
		);
	
	mImpl->GccRuntime =
		RegisterModuleEntry
		(
			MakeCLibraryEntry
			(
				"file:/usr/lib/libgcc_s.so.1",
				MakeId(u8"org.gnu", u8"gcc.libgcc_s"), Version(11, 2, 0), Version(3, 0),
				mImpl->CStdLib.get_key()
			)
		);

	mImpl->GccLibStdCpp =
		RegisterModuleEntry
		(
			MakeCLibraryEntry
			(
				"file:/usr/lib/libstdc++.so.6.0.30",
				MakeId(u8"org.gnu", u8"gcc.libstdc++"), Version(12, 1, 0), Version(3, 4, 0),
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key()
			)
		);

	mImpl->IcuData =
		RegisterModuleEntry
		(
			MakeIcuLibraryEntry
			(
				"file:/usr/lib/libicudata.so.76.1",
				MakeId(u8"org.unicode", u8"icu.data")
			)
		);

	mImpl->IcuUc =
		RegisterModuleEntry
		(
			MakeIcuLibraryEntry
			(
				"file:/usr/lib/libicuuc.so.76.1",
				MakeId(u8"org.unicode", u8"icu.uc"),
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key(),
				mImpl->GccLibStdCpp.get_key(),
				mImpl->IcuData.get_key()
			)
		);

	mImpl->IcuI18n =
		RegisterModuleEntry
		(
			MakeIcuLibraryEntry
			(
				"file:/usr/lib/libicui18n.so.76.1",
				MakeId(u8"org.unicode", u8"icu.i18n"),
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key(),
				mImpl->GccLibStdCpp.get_key(),
				mImpl->IcuUc.get_key()
			)
		);

	mImpl->KrosUtils =
		RegisterModuleEntry
		(
			MakeKrosLibraryEntry
			(
				"Kros.Utils", "Kros.Utils.so",
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key(),
				mImpl->GccLibStdCpp.get_key(),
				mImpl->IcuData.get_key(), mImpl->IcuI18n.get_key()
			)
		);

	mImpl->KrosCore =
		RegisterModuleEntry
		(
			MakeKrosLibraryEntry
			(
				"Kros.Core.Client", "Kros.Core.Client.so",
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key(),
				mImpl->GccLibStdCpp.get_key(),
				mImpl->IcuData.get_key(), mImpl->IcuI18n.get_key(),
				mImpl->KrosUtils.get_key()
			)
		);
	
	mImpl->KrosTestAppsCliContext =
		RegisterModuleEntry
		(
			MakeKrosTestAppEntry
			(
				"Cli-Context",
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key(),
				mImpl->GccLibStdCpp.get_key(),
				mImpl->IcuData.get_key(), mImpl->IcuI18n.get_key(),
				mImpl->KrosUtils.get_key(), mImpl->KrosCore.get_key()
			)
		);
	
	mImpl->KrosTestAppsCliTextActivity =
		RegisterModuleEntry
		(
			MakeKrosTestAppEntry
			(
				"Cli-TextActivity",
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key(),
				mImpl->GccLibStdCpp.get_key(),
				mImpl->IcuData.get_key(), mImpl->IcuI18n.get_key(),
				mImpl->KrosUtils.get_key(), mImpl->KrosCore.get_key()
			)
		);

	// TODO: What are the real minimum versions for Xorg libraries?
	mImpl->XorgXau =
		RegisterModuleEntry
		(
			MakeCLibraryEntry
			(
				"file:/usr/lib/libXau.so.6.0.0",
				MakeId(u8"org.freedesktop", u8"xorg.xau"), Version(1, 0, 9), Version(1, 0, 9),
				mImpl->CStdLib.get_key()
			)
		);
	mImpl->XorgXdmcp =
		RegisterModuleEntry
		(
			MakeCLibraryEntry
			(
				"file:/usr/lib/libXdmcp.so.6.0.0",
				MakeId(u8"org.freedesktop", u8"xorg.xdmcp"), Version(1, 1, 3), Version(1, 1, 3),
				mImpl->CStdLib.get_key()
			)
		);
	mImpl->XorgXcb =
		RegisterModuleEntry
		(
			MakeCLibraryEntry
			(
				"file:/usr/lib/libxcb.so.1.1.0",
				MakeId(u8"org.freedesktop", u8"xcb"), Version(1, 14), Version(1, 14),
				mImpl->CStdLib.get_key(), mImpl->XorgXau.get_key(), mImpl->XorgXdmcp.get_key()
			)
		);
	mImpl->XorgX11 =
		RegisterModuleEntry
		(
			MakeCLibraryEntry
			(
				"file:/usr/lib/libX11.so.6.4.0",
				MakeId(u8"org.freedesktop", u8"x11"), Version(1, 7, 3, 1), Version(1, 7, 3, 1),
				mImpl->CStdLib.get_key(), mImpl->Dl.get_key(), mImpl->XorgXcb.get_key()
			)
		);
	
	mImpl->GlvndDispatch =
		RegisterModuleEntry
		(
			MakeGlvndLibraryEntry
			(
				"file:/usr/lib/libGLdispatch.so.0",
				MakeId(u8"org.freedesktop", u8"glvnd.dispatch"),
				mImpl->CStdLib.get_key(), mImpl->Dl.get_key()
			)
		);
	
	mImpl->GlvndOpengl =
		RegisterModuleEntry
		(
			MakeGlvndLibraryEntry
			(
				"file:/usr/lib/libOpenGL.so.0",
				MakeId(u8"org.freedesktop", u8"glvnd.opengl"),
				mImpl->CStdLib.get_key(), mImpl->GlvndDispatch.get_key()
			)
		);

	mImpl->GlvndGlx =
		RegisterModuleEntry
		(
			MakeGlvndLibraryEntry
			(
				"file:/usr/lib/libGLX.so.0", MakeId(u8"org.freedesktop", u8"glvnd.glx"),
				mImpl->CStdLib.get_key(), mImpl->GlvndDispatch.get_key(), mImpl->Dl.get_key(),
				mImpl->XorgX11.get_key()
			)
		);

	mImpl->GlvndOpenglLegacy =
		RegisterModuleEntry
		(
			MakeGlvndLibraryEntry
			(
				"file:/usr/lib/libGL.so.1", MakeId(u8"org.freedesktop", u8"glvnd.gl"),
				mImpl->CStdLib.get_key(), mImpl->GlvndDispatch.get_key(), mImpl->GlvndGlx.get_key()
			)
		);

	mImpl->Echo =
		RegisterModuleEntry
		(
			MakeExecutableEntry
			(
				"file:/usr/bin/echo",
				MakeId(u8"org.gnu", u8"coreutils.echo"), Version(9, 1),
				mImpl->CStdLib.get_key()
			)
		);

	mImpl->Glxgears =
		RegisterModuleEntry
		(
			MakeExecutableEntry
			(
				"file:/usr/bin/glxgears",
				MakeId(u8"org.mesa3d", u8"mesa.demos.glxgears"), Version(8, 4, 0),
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GlvndOpenglLegacy.get_key(), mImpl->XorgX11.get_key()
			)
		);

	mImpl->Gdb =
		RegisterModuleEntry
		(
			MakeExecutableEntry
			(
				"file:/usr/bin/gdb",
				MakeId(u8"org.gnu", u8"gdb"), Version(12, 1),
				mImpl->CStdLib.get_key(), mImpl->CStdLibMath.get_key(), mImpl->GccRuntime.get_key(),
				mImpl->GccLibStdCpp.get_key()
				// TODO: more GDB dependancies
			)
		);

	// TODO: ...
}

TestDomain::~TestDomain()
{
}
