#ifndef Unicorn_Xr_Commands_UseFeatureDelta_hpp
#define Unicorn_Xr_Commands_UseFeatureDelta_hpp

#include <memory>
#include <Unicorn/Aux/Commands/Delta.hpp>

#include "Unicorn/Xr/Widgets/Features/Feature.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Commands
{
	template <typename T>
	class UseFeatureCommand;

	template <typename T>
	class UseFeatureDelta :
		Aux::Commands::Delta
	{
		public:
			virtual void Apply() override final;
			virtual void Unapply() override final;
		private:
			std::weak_ptr<T> mFeature;

			virtual void Apply(const std::shared_ptr<T> &feature) = 0;
			virtual void Unapply(const std::shared_ptr<T> &feature) = 0;
	};
}
}
}

#include "UseFeatureCommand.hpp"

#endif
