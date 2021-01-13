#include "Session.hpp"

#include "Native/NativeModule.hpp"

using namespace std;
using namespace Kros::Utils;

using namespace Kros::Core;
using namespace Kros::Core::Native;

namespace
{
	struct ModuleCache
	{
		unordered_map<Id, shared_ptr<Module>> ModulesById;

		ModuleCache()
		{
			auto boostAtomic = NativeModule::Qnd("org.boost.Boost.Atomic", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/external/boost/stage/lib/libboost_atomic.so.1.66.0");
			auto boostChrono = NativeModule::Qnd("org.boost.Boost.Chrono", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/external/boost/stage/lib/libboost_chrono.so.1.66.0");
			auto boostFilesystem = NativeModule::Qnd("org.boost.Boost.Filesystem", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/external/boost/stage/lib/libboost_filesystem.so.1.66.0");
			auto boostIostreams = NativeModule::Qnd("org.boost.Boost.Iostreams", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/external/boost/stage/lib/libboost_iostreams.so.1.66.0");
			auto boostLocale = NativeModule::Qnd("org.boost.Boost.Locale", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/external/boost/stage/lib/libboost_locale.so.1.66.0");
			auto boostSystem = NativeModule::Qnd("org.boost.Boost.System", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/external/boost/stage/lib/libboost_system.so.1.66.0");
			auto boostThread = NativeModule::Qnd("org.boost.Boost.Thread", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/external/boost/stage/lib/libboost_thread.so.1.66.0");
			auto krosUtils = NativeModule::Qnd("0.Kros.Utils.C++", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/Kros.Utils/Debug/Kros.Utils.so");

			AddModule(boostAtomic);
			AddModule(boostChrono);
			AddModule(boostFilesystem);
			AddModule(boostIostreams);
			AddModule(boostLocale);
			AddModule(boostSystem);
			AddModule(boostThread);
			AddModule(krosUtils);
		}

		void AddModule(shared_ptr<Module> &&module)
		{
			Id id = module->GetId();
			ModulesById.insert({id, move(module)});
		}
	};
}

Session::Session(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	Activity(move(runtimes))
{
}

shared_ptr<Session> Session::GetSession()
{
	return static_pointer_cast<Session>(shared_from_this());
}

shared_ptr<Module> Session::GetModule(const Id &id)
{
	static ModuleCache sCache;

	return sCache.ModulesById.at(id);
}
