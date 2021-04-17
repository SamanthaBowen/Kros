#ifndef Kros_XrUi_Commands_UseFeatureDelta_hpp
#define Kros_XrUi_Commands_UseFeatureDelta_hpp

#include <memory>
#include <Kros/Aux/Editing/Delta.hpp>

namespace Kros::XrUi::Commands
{
	template <typename TFeature>
	class UseFeatureDelta :
		Aux::Editing::Delta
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

#endif
