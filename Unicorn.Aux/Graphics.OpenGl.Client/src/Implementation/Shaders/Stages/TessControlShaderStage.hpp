#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TessControlShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TessControlShaderStage_hpp

#include "../ShaderStage.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class TessControlShaderStage :
		public ShaderStage
	{
		friend class OpenGl::ShaderLayer;

		public:
			// Tess Control, Tess Evalution, Geometry, Fragment
			GLint GetMaxInputComponents();

			// Tess Control
			GLint GetMaxTessPatchComponents();

			// Vertex, Tess Control, Tess Evaluation, Geometry
			GLint GetMaxOutputComponents();

			// Tess Control, Geometry
			GLint GetMaxTotalOutputComponents();
		private:
			TessControlShaderStage();
	};
}
}
}
}

#endif
