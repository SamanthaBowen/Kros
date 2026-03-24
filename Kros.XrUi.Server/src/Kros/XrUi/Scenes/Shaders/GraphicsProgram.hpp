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

#ifndef Kros_XrUi_Scenes_Shaders_GraphicsProgram_hpp
#define Kros_XrUi_Scenes_Shaders_GraphicsProgram_hpp

#include "ShaderHandle.hpp"
#include "Subparameter.hpp"

namespace Kros::XrUi::Scenes
{
	class GraphicsProgram
	{
		public:
			void AttachShader(ShaderHandle shader);
			const ShaderHandle& GetVertexShader() const;
			ShaderHandle& GetVertexShader();
			const ShaderHandle& GetTesselationControlShader() const;
			ShaderHandle& GetTesselationControlShader();
			const ShaderHandle& GetTesselationEvaluationShader() const;
			ShaderHandle& GetTesselationEvaluationShader();
			const ShaderHandle& GetGeometryShader() const;
			ShaderHandle& GetGeometryShader();
			const ShaderHandle& GetFragmentShader() const;
			ShaderHandle& GetFragmentShader();

			void SetSubparameter(Subparameter subparameter, std::string uniformName);
			const std::unordered_map<Subparameter, std::string>& GetUniformNamesBySubparameter() const;
			std::unordered_map<Subparameter, std::string>& GetUniformNamesBySubparameter();
		private:
			std::unordered_map<Subparameter, std::string> mSubparameterUniforms;
			// TODO: Map Parameters and Subparameters to GLSL Uniform Locations

			ShaderHandle mVertex;
			ShaderHandle mTesselationControl;
			ShaderHandle mTesselationEvaluation;
			ShaderHandle mGeometry;
			ShaderHandle mFragment;
	};

	inline const ShaderHandle& GraphicsProgram::GetVertexShader() const
	{
		return mVertex;
	}

	inline ShaderHandle& GraphicsProgram::GetVertexShader()
	{
		return mVertex;
	}

	inline const ShaderHandle& GraphicsProgram::GetTesselationControlShader() const
	{
		return mTesselationControl;
	}

	inline ShaderHandle& GraphicsProgram::GetTesselationControlShader()
	{
		return mTesselationControl;
	}

	inline const ShaderHandle& GraphicsProgram::GetTesselationEvaluationShader() const
	{
		return mTesselationEvaluation;
	}

	inline ShaderHandle& GraphicsProgram::GetTesselationEvaluationShader()
	{
		return mTesselationEvaluation;
	}

	inline const ShaderHandle& GraphicsProgram::GetGeometryShader() const
	{
		return mGeometry;
	}

	inline ShaderHandle& GraphicsProgram::GetGeometryShader()
	{
		return mGeometry;
	}

	inline const ShaderHandle& GraphicsProgram::GetFragmentShader() const
	{
		return mFragment;
	}

	inline ShaderHandle& GraphicsProgram::GetFragmentShader()
	{
		return mFragment;
	}

	inline const std::unordered_map<Subparameter, std::string>& GraphicsProgram::GetUniformNamesBySubparameter() const
	{
		return mSubparameterUniforms;
	}

	inline std::unordered_map<Subparameter, std::string>& GraphicsProgram::GetUniformNamesBySubparameter()
	{
		return mSubparameterUniforms;
	}
}

#endif
