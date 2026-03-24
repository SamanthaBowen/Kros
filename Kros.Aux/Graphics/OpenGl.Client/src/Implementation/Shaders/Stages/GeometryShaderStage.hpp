/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_GeometryShaderStage_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_GeometryShaderStage_hpp

#include "../ShaderStage.hpp"

namespace Kros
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
