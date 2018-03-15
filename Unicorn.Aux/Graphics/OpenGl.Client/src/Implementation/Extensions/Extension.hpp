#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Extension_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Extension_hpp

#include <string>

#include "ExtensionName.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class ExtensionLayer;

	class Extension
	{
		friend class OpenGl::ExtensionLayer;

		public:
			Extension(Extension &&obj);
			const ExtensionName &GetName() const;
		private:
			ExtensionName mName;

			Extension(ExtensionName name);
	};

	inline const ExtensionName &Extension::GetName() const
	{
		return mName;
	}
}
}
}
}

#endif
