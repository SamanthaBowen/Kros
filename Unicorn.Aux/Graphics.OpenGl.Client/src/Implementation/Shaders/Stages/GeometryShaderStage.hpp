#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_GeometryShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_GeometryShaderStage_hpp

#include "../ShaderStage.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class GeometryShaderStage :
		public ShaderStage
	{
		friend class OpenGl::ShaderLayer;

		public:
			// Tess Control, Tess Evalation, Geometery, Fragment
			GLint GetMaxInputComponents();

			// Vertex, Geometry
			GLint GetMaxVaryingComponents();

			// Geometry
			GLint GetMaxOutputVertices();

			// Vertex, Tess Control, Tess Evaluation, Geometry
			GLint GetMaxOutputComponents();

			// Tess Control, Geometry
			GLint GetMaxTotalOutputComponents();
		private:
			GeometryShaderStage();
	};
}
}
}
}

#endif
