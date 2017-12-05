#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Extension_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Extension_hpp

#include <string>

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class Extension
	{
		friend class OpenGl::Context;

		public:
			const std::string Name;

			Extension(Extension &&rhs);
		private:
			Extension(std::string &&name);
	};
}
}
}
}

#endif
