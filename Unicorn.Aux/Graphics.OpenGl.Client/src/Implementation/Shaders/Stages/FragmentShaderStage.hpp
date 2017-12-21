#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_FragmentShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_FragmentShaderStage_hpp

#include "../ShaderStage.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class FragmentShaderStage :
		public ShaderStage
	{
		friend class OpenGl::ShaderLayer;

		public:
			// Tess Control, Tess Evaluation, Geometry, Fragment
			GLint GetMaxInputComponents();

			// Vertex, Fragment
			GLint GetMaxUniformVectors();
		private:
			FragmentShaderStage();
	};
}
}
}
}

#endif
