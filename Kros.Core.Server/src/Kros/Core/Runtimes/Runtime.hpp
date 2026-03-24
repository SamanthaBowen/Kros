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

#ifndef Kros_Core_Runtimes_Runtime_hpp
#define Kros_Core_Runtimes_Runtime_hpp

#include <future>
#include <Kros/Core/Contexts/EntryContext.hpp>
#include <Kros/Core/Runtimes/RuntimeState.hpp>
#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "StopReason.hpp"

namespace Kros::Core
{
	class AppInstance;
	class EntryContext;

	class Runtime :
		public Opaque
	{
		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			virtual ~Runtime() = default;

			std::shared_ptr<AppInstance> GetAppInstance();
			std::shared_ptr<EntryContext> GetEntryContext();

			virtual RuntimeState GetState() const = 0;
			virtual std::shared_future<StopReason> GetStopReason() const = 0;

			virtual void Resume() = 0;
			virtual void ForcePause() = 0;
			virtual void ForceStop() = 0;
		protected:
			Runtime();

			void NameAppInstanceOpaqueProcFunc(OpaqueProcFunc opaqueProcFunc, Symbol symbol);
			OpaqueProcFunc CreateProvidedOpaqueProcFunc(OpaqueProcFunc::SelfReferentialTag_t tag, std::function<Object (OpaqueProc)> implementation);
		private:
			std::shared_ptr<AppInstance> mAppInstance;
			std::shared_ptr<EntryContext> mEntryContext;

			virtual void ReleaseProvidedOpaque(OpaqueStub stub) = 0;
	};
}

#include "Kros/Core/Applications/AppInstance.hpp"

#endif
