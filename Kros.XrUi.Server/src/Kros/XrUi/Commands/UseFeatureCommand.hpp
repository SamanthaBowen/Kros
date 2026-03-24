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

#ifndef Kros_XrUi_Commands_UseFeatureCommand_hpp
#define Kros_XrUi_Commands_UseFeatureCommand_hpp

#include <memory>
#include <Kros/Aux/Commands/Command.hpp>

#include "Kros/Xr/Widgets/Features/Feature.hpp"

namespace Kros::XrUi::Commands
{
	template <typename T>
	class UseFeatureDelta;

	template <typename T>
	class UseFeatureCommand :
		Aux::Commands::Command
	{
		public:
			virtual std::shared_ptr<const Aux::Commands::Delta> Execute() final
			{
				auto delta = ExecuteUnrecorded();


			}
		protected:
			virtual std::shared_ptr<const UseFeatureDelta> ExecuteUnrecorded() = 0;
		private:
			std::shared_ptr<Widgets::Features::Feature<T>> mTarget;

			UseFeatureCommand(const std::shared_ptr<Widgets::Features::Feature<T>> &target);
	};

	template <typename T>
	UseFeatureCommand<T>::UseFeatureCommand(const std::shared_ptr<Widgets::Features::Feature<T>> &target) :
		mTarget(target)
	{
	}
}

#include "UseFeatureDelta.hpp"

#endif
