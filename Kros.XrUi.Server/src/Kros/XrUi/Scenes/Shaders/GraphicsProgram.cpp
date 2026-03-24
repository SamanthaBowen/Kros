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

#include "GraphicsProgram.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

void GraphicsProgram::AttachShader(ShaderHandle shader)
{
	switch (shader.GetStage())
	{
		case ShaderStage::Vertex:
			mVertex = move(shader);
			break;
		case ShaderStage::TesselationControl:
			mTesselationControl = move(shader);
			break;
		case ShaderStage::TesselationEvaluation:
			mTesselationEvaluation = move(shader);
			break;
		case ShaderStage::Geometry:
			mGeometry = move(shader);
			break;
		case ShaderStage::Fragment:
			mFragment = move(shader);
			break;
		case ShaderStage::Compute:
			throw invalid_argument("Can not attach a Computer shader to Graphics Program.");
	}
}

void GraphicsProgram::SetSubparameter(Subparameter subparameter, string uniformName)
{
	if (mSubparameterUniforms.count(subparameter))
		mSubparameterUniforms.at(subparameter) = move(uniformName);
	else
		mSubparameterUniforms.emplace(subparameter, move(uniformName));
}
