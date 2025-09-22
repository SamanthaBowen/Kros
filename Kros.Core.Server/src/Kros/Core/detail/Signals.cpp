#include "Signals.hpp"

#include <optional>

using namespace std;
using namespace Kros::Core::detail;

namespace
{
	using sigaction_t = struct sigaction;

	struct SignalSetting
	{
		sigaction_t Default;
		std::optional<Signals::Event> Override;

		SignalSetting(Signals::Event event) :
			Default(sigaction_t {}),
			Override(std::move(event))
		{
		}

		SignalSetting(nullopt_t event) :
			Default(sigaction_t {}),
			Override(event)
		{
		}
	};

	struct Impl
	{
		std::map<int, SignalSetting> Settings;
	};
	
	Impl gImpl;
	
	void HandleSignal(int signal, siginfo_t* info, void* ucontext)
	{
		return gImpl.Settings.at(signal).Override.value()(signal, info, (ucontext_t*)(ucontext));
	}
}

Signals::Event& Signals::Override(int signal)
{
	auto settingIter = gImpl.Settings.find(signal);

	if (settingIter != gImpl.Settings.end())
		return settingIter->second.Override.value();
	else
	{
		settingIter = gImpl.Settings.emplace(signal, Signals::Event {}).first;

		sigaction_t newSigaction {};
		newSigaction.sa_sigaction = &HandleSignal;
		newSigaction.sa_flags = SA_NODEFER | SA_SIGINFO;
		
		// TODO: If one of the handlers raises a handled signal, don't recurse that handler, but allow the other handlers to run.
		
		sigaction(signal, &newSigaction, &settingIter->second.Default);
		
		return settingIter->second.Override.value();
	}
}

void Signals::Ignore(int signal)
{
	auto settingIter = gImpl.Settings.find(signal);

	if (settingIter != gImpl.Settings.end())
	{
		if (settingIter->second.Override)
			throw logic_error("Can not Ignore after overriding signal.");
	}
	else
	{
		settingIter = gImpl.Settings.emplace(signal, nullopt).first;

		sigaction_t newSigaction {};
		newSigaction.sa_handler = SIG_IGN;

		sigaction(signal, &newSigaction, &settingIter->second.Default);
	}
}

void Signals::Restore(int signal)
{
	sigaction(signal, &gImpl.Settings.at(signal).Default, nullptr);
	gImpl.Settings.erase(signal);
}
