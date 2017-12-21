#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ComputeShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ComputeShaderStage_hpp

#include "../ShaderStage.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class ComputeShaderStage :
		public ShaderStage
	{
		friend class OpenGl::ShaderLayer;

		public:
			// TODO: GL_MAX_COMPUTE_WORK_GROUP_COUNT, GL_MAX_COMPUTE_WORK_GROUP_SIZE
		private:
			ComputeShaderStage();
	};
}
}
}
}

#endif
