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
	template <typename TFeature>
	class UseFeatureDelta :
		Aux::Commands::Delta
	{
		protected:
			inline std::shared_ptr<TFeature> GetFeature()
			{
				return mFeature.lock();
			}
		private:
			std::weak_ptr<TFeature> mFeature;
	};
}
}
}

#endif
