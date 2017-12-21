#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TessEvaluationShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TessEvaluationShaderStage_hpp

#include "../ShaderStage.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class TessEvaluationShaderStage :
		public ShaderStage
	{
		friend class OpenGl::ShaderLayer;

		public:
			// Tess Control, Tess Evaluation, Geometry, Fragment
			GLint GetMaxInputComponents();

			// Vertex, Tess Control, Tess Evalution, Geometry
			GLint GetMaxOutputComponents();
		private:
			TessEvaluationShaderStage();
	};
}
}
}
}

#endif
