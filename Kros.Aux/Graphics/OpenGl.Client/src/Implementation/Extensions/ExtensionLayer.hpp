#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ExtensionLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ExtensionLayer_hpp

#include <optional>
#include <vector>

#include "Extension.hpp"
#include "ExtensionFilter.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class ExtensionLayer
	{
		friend class Context;

		public:
			const std::vector<Extension> &GetActiveExtensions();
			const std::string &GetActiveExtensionsString();
		private:
			std::vector<ExtensionFilter> mFilters;
			std::vector<Extension> mActiveExtensions;
			std::optional<std::string> mActiveExtensionsString;

			ExtensionLayer();
			bool GetIsAllowed(const Extension &extension) const;
			void UpdateActiveExtensionsString();
	};

	inline const std::vector<Extension> &ExtensionLayer::GetActiveExtensions()
	{
		return mActiveExtensions;
	}
}
}
}
}

#endif
