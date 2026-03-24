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

#include <Shim/gl_arb/30_shader_objects/ArbObjectManager.hpp>
#include <stdexcept>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline ShaderLayer *GetShaderLayer()
{
	return Context::GetCurrent()->GetShaderLayer();
}

ArbObjectManager ArbObjectManager::Instance;

ArbObjectManager::ArbObjectManager() :
	mNextIndex(0)
{
}

ArbObjectRef ArbObjectManager::GetObject(GLhandleARB handle)
{
	auto index = handle - 1;

	return ArbObjectRef(handle, &mObjects.at(index));
}

Program ArbObjectManager::GetProgram(GLhandleARB handle)
{
	if (handle == 0)
		return GetShaderLayer()->GetProgram(0);
	else
		return GetObject(handle).AsProgram();
}

size_t ArbObjectManager::FreeIndex()
{
	while ((mNextIndex < mObjects.size()) && (mObjects.at(mNextIndex).VanillaId != 0))
		++mNextIndex;

	while (mObjects.size() <= mNextIndex)
		mObjects.emplace_back();

	return mNextIndex++;
}

ArbObjectRef ArbObjectManager::FindObject(Program program)
{
	for (size_t index = 0; index < mObjects.size(); ++index)
	{
		auto &data = mObjects[index];

		if (data.Type == GL_PROGRAM_OBJECT_ARB && data.VanillaId == program.Id)
			return ArbObjectRef(index + 1, &data);
	}

	throw logic_error("Program was not created via a ARB extension but access to it was attempted through a ARB extension.");
}

ArbObjectRef ArbObjectManager::FindObject(Shader shader)
{
	for (size_t index = 0; index < mObjects.size(); ++index)
	{
		auto &data = mObjects[index];

		if (data.Type == GL_SHADER_OBJECT_ARB && data.VanillaId == shader.Id)
			return ArbObjectRef(index + 1, &data);
	}

	throw logic_error("Shader was not created via a ARB extension but access to it was attempted through a ARB extension.");
}

ArbObjectRef ArbObjectManager::CreateProgram()
{
	auto index = FreeIndex();
	auto program = GetShaderLayer()->CreateProgram();
	auto &data = mObjects[index];

	data.VanillaId = program.Id;
	data.Type = GL_PROGRAM_OBJECT_ARB;

	return GetObject(index + 1);
}

ArbObjectRef ArbObjectManager::CreateShader(GLenum shaderType)
{
	auto index = FreeIndex();
	auto shader = GetShaderLayer()->CreateShader(shaderType);
	auto &data = mObjects[index];

	data.VanillaId = shader.Id;
	data.Type = GL_SHADER_OBJECT_ARB;

	return GetObject(index + 1);
}

void ArbObjectManager::DeleteObject(ArbObjectRef object)
{
	switch (mObjects.at(object.Handle - 1).Type)
	{
		case GL_PROGRAM_OBJECT_ARB:
			GetShaderLayer()->DeleteProgram(object.AsProgram());
			break;
		case GL_SHADER_OBJECT_ARB:
			GetShaderLayer()->DeleteShader(object.AsShader());
			break;
	}

	size_t index = object.Handle - 1;
	mObjects.at(index) = nullptr;
	mNextIndex = std::min(index, mNextIndex);
}
