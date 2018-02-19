#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ComputeShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ComputeShaderStage_hpp

#include "../ShaderStage.hpp"
#include "ComputeDimension.hpp"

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
			constexpr ComputeDimension GetDimension(GLuint dimension)
			{
				// TODO: Check for Error.
				return ComputeDimension(ComputeDimensionName(dimension));
			}

			constexpr ComputeDimension GetXDimension()
			{
				return ComputeDimension(ComputeDimensionName::X);
			}

			constexpr ComputeDimension GetYDimension()
			{
				return ComputeDimension(ComputeDimensionName::Y);
			}

			constexpr ComputeDimension GetZDimension()
			{
				return ComputeDimension(ComputeDimensionName::Z);
			}
		private:
			ComputeShaderStage();
	};
}
}
}
}

#endif
