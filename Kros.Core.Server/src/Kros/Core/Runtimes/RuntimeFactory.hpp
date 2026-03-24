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

#ifndef Kros_Core_Runtimes_RuntimeFactory_hpp
#define Kros_Core_Runtimes_RuntimeFactory_hpp

#include <unordered_set>

#include "RuntimeFactoryInputType.hpp"

namespace Kros::Core
{
	class Runtime;

	class RuntimeFactory
	{
		public:
			const RuntimeFactoryInputType& GetSetupType() const;
			std::shared_ptr<Runtime> CreateRuntime(const RuntimeSetup& obj);
		protected:
			RuntimeFactory(RuntimeFactoryInputType setupType);
		private:
			RuntimeFactoryInputType mSetupType;

			virtual std::shared_ptr<Runtime> CreateRuntimeImpl(const RuntimeSetup& obj) = 0;
	};

	inline const RuntimeFactoryInputType& RuntimeFactory::GetSetupType() const
	{
		return mSetupType;
	}
}

#include "Runtime.hpp"

#endif
