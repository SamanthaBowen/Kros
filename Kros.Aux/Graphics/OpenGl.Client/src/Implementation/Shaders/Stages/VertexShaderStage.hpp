#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_VertexShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_VertexShaderStage_hpp

#include "../ShaderStage.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class VertexShaderStage :
		public ShaderStage
	{
		friend class OpenGl::ShaderLayer;

		public:
			// Vertex
			GLint GetMaxVertexAttributes();

			// Vertex, Fragment
			GLint GetMaxUniformVectors();

			// Vertex, Geometry
			GLint GetMaxVaryingComponents();

			// Vertex, Tess Control, Tess Evalution, Geometry
			GLint GetMaxOutputComponents();
		private:
			VertexShaderStage();
	};
}
}
}
}

#endif
