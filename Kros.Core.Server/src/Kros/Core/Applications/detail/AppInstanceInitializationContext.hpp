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

#ifndef Kros_Core_Applications_detail_AppInstanceInitializationContext_hpp
#define Kros_Core_Applications_detail_AppInstanceInitializationContext_hpp

#include "Kros/Core/Contexts/Context.hpp"

namespace Kros::Core::detail
{
	class AppInstanceInitializationContext :
		public Context
	{
		public:
			using direct_bases = std::tuple<Context>;

			// TODO: static Symbol symbol();
			// TODO: static OpaqueClass symbolic_type();

			AppInstanceInitializationContext(std::shared_ptr<AppInstance> appInstance);

			virtual std::shared_ptr<Runtime> GetRuntime() override final;
			virtual std::shared_ptr<AppInstance> GetAppInstance() override final;
			virtual std::shared_ptr<Domain> GetDomain() override final;
			virtual std::shared_ptr<Task> GetTask() override final;
		private:
			std::shared_ptr<AppInstance> mAppInstance;

			inline virtual Context* GetContinuation() override final { return this; }
	};
};

#endif
