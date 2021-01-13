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
