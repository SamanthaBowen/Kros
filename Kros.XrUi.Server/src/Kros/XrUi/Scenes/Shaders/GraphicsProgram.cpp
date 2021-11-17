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
