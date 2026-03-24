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

#include "Shader.hpp"

#include <algorithm>
#include <iostream>

#include <glslang/Public/ShaderLang.h>

#include "Implementation/Context.hpp"
#include "Originals/gl_core/Shader.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

namespace
{
	class Glslang
	{
		public:
			static const Glslang Instance;

			inline void Touch() const
			{
			}
		private:
			Glslang()
			{
				glslang::InitializeProcess();
			}

			~Glslang()
			{
				glslang::FinalizeProcess();
			}
	};

	const Glslang Glslang::Instance;
}

void Shader::GetParameter(GLenum pname, GLint &param)
{
	switch (pname)
	{
		case GL_SHADER_SOURCE_LENGTH:
			param = GetSourceLength();
			break;
		case GL_SHADER_TYPE:
			param = GetShaderType();
			break;
		default:
			Originals::gl_core::GetShaderiv(Id, pname, &param);
			break;
	}
}

void Shader::GetParameter(GLenum pname, GLint (&param)[])
{
	switch (pname)
	{
		case GL_SHADER_SOURCE_LENGTH:
		case GL_SHADER_TYPE:
			GetParameter(pname, param[0]);
			break;
		default:
			Originals::gl_core::GetShaderiv(Id, pname, &param[0]);
			break;
	}
}

GLenum Shader::GetShaderType()
{
	GLenum shaderType;

	Originals::gl_core::GetShaderiv(Id, GL_SHADER_TYPE, reinterpret_cast<GLint*>(&shaderType));
	return shaderType;
}

basic_string<GLchar> Shader::GetInfoLog()
{
	// TODO: Implement

	return "Kros.Aux.OpenGl does not currently provide a helpful shader info log.";
}

GLsizei Shader::GetSourceLength()
{
	GLsizei length = 0;

	for (auto &&source : *mLayer->mShaders[Id].Sources)
		length += source.length();

	return length;
}

basic_string<GLchar> Shader::GetSource()
{
	basic_string<GLchar> str;
	GLsizei length = GetSourceLength();
	str.reserve(length);

	for (auto &&source : *mLayer->mShaders[Id].Sources)
		str.append(source);

	return str;
}

static TBuiltInResource GetGlslangResource();

static void HookAndSetShader
(
	const GLuint id,
	EShLanguage stage,
	vector<const GLchar *> &&strings,
	vector<GLsizei> &&lengths,
	basic_string<GLchar> hook
)
{
	glslang::TShader shader(stage);
	shader.setEnvInput(glslang::EShSourceGlsl, stage, glslang::EShClientOpenGL, 110);
	shader.setPreamble("#define main kros_OriginalMain\n");
	shader.setStringsWithLengths(strings.data(), lengths.data(), strings.size());

	TBuiltInResource resources = GetGlslangResource();
	std::string adaptedSource;
	glslang::TShader::ForbidIncluder includer;

	if (!shader.preprocess(&resources, 110, ENoProfile, false, true, EShMsgOnlyPreprocessor, &adaptedSource, includer))
	{
		cout << "Failed to Preprocess Vertex Shader" << endl;
		// TODO: Error
	}

	hook = "\n" + hook;

	strings.clear();
	lengths.clear();

	strings.push_back(adaptedSource.c_str());
	lengths.push_back(adaptedSource.size());
	strings.push_back(hook.c_str());
	lengths.push_back(hook.size());

	Originals::gl_core::ShaderSource(id, strings.size(), strings.data(), lengths.data());
}

void Shader::SetSource(vector<basic_string<GLchar>> sources)
{
	Glslang::Instance.Touch();

	*mLayer->mShaders[Id].Sources = sources;

	vector<const GLchar *> strings;
	vector<GLsizei> lengths;

	strings.reserve(sources.size());
	lengths.reserve(sources.size());

	for (size_t i = 0; i < sources.size(); ++i)
	{
		strings.push_back(sources[i].c_str());
		lengths.push_back(sources[i].size());
	}

	switch (GetShaderType())
	{
		case GL_VERTEX_SHADER:
		{
			HookAndSetShader
			(
				Id, EShLangVertex, move(strings), move(lengths),
				"uniform int kros_FramebufferId;\n"
				"uniform mat4 kros_PostProjectionMatrix;\n"
				"void main()\n"
				"{\n"
				"	kros_OriginalMain();\n"
				"	gl_Position = kros_PostProjectionMatrix * gl_Position;\n"
				"}\n"
			);
		}
			break;
		case GL_FRAGMENT_SHADER:
		{
			HookAndSetShader
			(
				Id, EShLangFragment, move(strings), move(lengths),
				"uniform int kros_FramebufferId;\n"
				//"uniform mat4 kros_PostProjectionMatrix;\n"
				"void main()\n"
				"{\n"
				"	kros_OriginalMain();\n"
				""
				"}\n"
			);
		}
			break;
		default:
			Originals::gl_core::ShaderSource(Id, sources.size(), strings.data(), lengths.data());
			break;
	}
}

void Shader::Compile()
{
	Originals::gl_core::CompileShader(Id);
}

void Shader::Specialize
(
	std::basic_string<GLchar> entryPoint,
	GLuint constantsCount,
	const GLuint (&constantIndexes)[],
	const GLuint (&constantValues)[]
)
{
	Originals::gl_core::SpecializeShader
	(
		Id,
		entryPoint.c_str(),
		constantsCount,
		&constantIndexes[0],
		&constantValues[0]
	);
}

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

static TBuiltInResource GetGlslangResource()
{
	auto &context = *Context::GetCurrent();
	TBuiltInResource resource;

	// TODO: Replace *_ARB macros with the vanilla ones.
	context.Get(GL_MAX_LIGHTS, resource.maxLights);
	context.Get(GL_MAX_CLIP_PLANES, resource.maxClipPlanes);
	context.Get(GL_MAX_TEXTURE_UNITS, resource.maxTextureUnits);
	context.Get(GL_MAX_TEXTURE_COORDS_ARB, resource.maxTextureCoords);
	context.Get(GL_MAX_VERTEX_ATTRIBS, resource.maxVertexAttribs);
	context.Get(GL_MAX_VERTEX_UNIFORM_COMPONENTS, resource.maxVertexUniformComponents);
	context.Get(GL_MAX_VARYING_FLOATS, resource.maxVaryingFloats);
	context.Get(GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS, resource.maxVertexTextureImageUnits);
	context.Get(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, resource.maxCombinedTextureImageUnits);
	context.Get(GL_MAX_TEXTURE_IMAGE_UNITS, resource.maxTextureImageUnits);
	context.Get(GL_MAX_FRAGMENT_UNIFORM_COMPONENTS, resource.maxFragmentUniformComponents);
	context.Get(GL_MAX_DRAW_BUFFERS, resource.maxDrawBuffers);
	context.Get(GL_MAX_VERTEX_UNIFORM_VECTORS, resource.maxVertexUniformVectors);
	context.Get(GL_MAX_VARYING_VECTORS, resource.maxVaryingVectors);
	context.Get(GL_MAX_FRAGMENT_UNIFORM_VECTORS, resource.maxFragmentUniformVectors);

	// TODO: Bleh, close enough?
	context.Get(GL_MAX_VERTEX_OUTPUT_COMPONENTS, resource.maxVertexOutputVectors);
	context.Get(GL_MAX_FRAGMENT_INPUT_COMPONENTS, resource.maxFragmentInputVectors);

	context.Get(GL_MIN_PROGRAM_TEXEL_OFFSET, resource.minProgramTexelOffset);
	context.Get(GL_MAX_PROGRAM_TEXEL_OFFSET, resource.maxProgramTexelOffset);
	context.Get(GL_MAX_CLIP_DISTANCES, resource.maxClipDistances);
	context.Get(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 0, resource.maxComputeWorkGroupCountX);
	context.Get(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 1, resource.maxComputeWorkGroupCountY);
	context.Get(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 2, resource.maxComputeWorkGroupCountZ);
	context.Get(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 0, resource.maxComputeWorkGroupSizeX);
	context.Get(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 1, resource.maxComputeWorkGroupSizeY);
	context.Get(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 2, resource.maxComputeWorkGroupSizeZ);
	context.Get(GL_MAX_COMPUTE_UNIFORM_COMPONENTS, resource.maxComputeUniformComponents);
	context.Get(GL_MAX_COMPUTE_TEXTURE_IMAGE_UNITS, resource.maxComputeTextureImageUnits);
	context.Get(GL_MAX_COMPUTE_IMAGE_UNIFORMS, resource.maxComputeImageUniforms);
	context.Get(GL_MAX_COMPUTE_ATOMIC_COUNTERS, resource.maxComputeAtomicCounters);
	context.Get(GL_MAX_COMPUTE_ATOMIC_COUNTER_BUFFERS, resource.maxComputeAtomicCounterBuffers);
	context.Get(GL_MAX_VARYING_COMPONENTS, resource.maxVaryingComponents);
	context.Get(GL_MAX_VERTEX_OUTPUT_COMPONENTS, resource.maxVertexOutputComponents);
	context.Get(GL_MAX_GEOMETRY_INPUT_COMPONENTS, resource.maxGeometryInputComponents);
	context.Get(GL_MAX_GEOMETRY_OUTPUT_COMPONENTS, resource.maxGeometryOutputComponents);
	context.Get(GL_MAX_FRAGMENT_INPUT_COMPONENTS, resource.maxFragmentInputComponents);
	context.Get(GL_MAX_IMAGE_UNITS, resource.maxImageUnits);
	context.Get(GL_MAX_COMBINED_IMAGE_UNITS_AND_FRAGMENT_OUTPUTS, resource.maxCombinedImageUnitsAndFragmentOutputs);
	context.Get(GL_MAX_COMBINED_SHADER_OUTPUT_RESOURCES, resource.maxCombinedShaderOutputResources);
	context.Get(GL_MAX_IMAGE_SAMPLES, resource.maxImageSamples);
	context.Get(GL_MAX_VERTEX_IMAGE_UNIFORMS, resource.maxVertexImageUniforms);
	context.Get(GL_MAX_TESS_CONTROL_IMAGE_UNIFORMS, resource.maxTessControlImageUniforms);
	context.Get(GL_MAX_TESS_EVALUATION_IMAGE_UNIFORMS, resource.maxTessEvaluationImageUniforms);
	context.Get(GL_MAX_GEOMETRY_IMAGE_UNIFORMS, resource.maxGeometryImageUniforms);
	context.Get(GL_MAX_FRAGMENT_IMAGE_UNIFORMS, resource.maxFragmentImageUniforms);
	context.Get(GL_MAX_COMBINED_IMAGE_UNIFORMS, resource.maxCombinedImageUniforms);
	context.Get(GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS, resource.maxGeometryTextureImageUnits);
	context.Get(GL_MAX_GEOMETRY_OUTPUT_VERTICES, resource.maxGeometryOutputVertices);
	context.Get(GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS, resource.maxGeometryTotalOutputComponents);
	context.Get(GL_MAX_GEOMETRY_UNIFORM_COMPONENTS, resource.maxGeometryUniformComponents);
	context.Get(GL_MAX_GEOMETRY_VARYING_COMPONENTS_ARB, resource.maxGeometryVaryingComponents);
	context.Get(GL_MAX_TESS_CONTROL_INPUT_COMPONENTS, resource.maxTessControlInputComponents);
	context.Get(GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS, resource.maxTessControlOutputComponents);
	context.Get(GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS, resource.maxTessControlTextureImageUnits);
	context.Get(GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS, resource.maxTessControlUniformComponents);
	context.Get(GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS, resource.maxTessControlTotalOutputComponents);
	context.Get(GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS, resource.maxTessEvaluationInputComponents);
	context.Get(GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS, resource.maxTessEvaluationOutputComponents);
	context.Get(GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS, resource.maxTessEvaluationTextureImageUnits);
	context.Get(GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS, resource.maxTessEvaluationUniformComponents);
	context.Get(GL_MAX_TESS_PATCH_COMPONENTS, resource.maxTessPatchComponents);
	context.Get(GL_PATCH_VERTICES, resource.maxPatchVertices);
	context.Get(GL_MAX_TESS_GEN_LEVEL, resource.maxTessGenLevel);
	context.Get(GL_MAX_VIEWPORTS, resource.maxViewports);
	context.Get(GL_MAX_VERTEX_ATOMIC_COUNTERS, resource.maxVertexAtomicCounters);
	context.Get(GL_MAX_TESS_CONTROL_ATOMIC_COUNTERS, resource.maxTessControlAtomicCounters);
	context.Get(GL_MAX_TESS_EVALUATION_ATOMIC_COUNTERS, resource.maxTessEvaluationAtomicCounters);
	context.Get(GL_MAX_GEOMETRY_ATOMIC_COUNTERS, resource.maxGeometryAtomicCounters);
	context.Get(GL_MAX_FRAGMENT_ATOMIC_COUNTERS, resource.maxFragmentAtomicCounters);
	context.Get(GL_MAX_COMBINED_ATOMIC_COUNTERS, resource.maxCombinedAtomicCounters);

	// TODO: Close enough?
	context.Get(GL_MAX_ATOMIC_COUNTER_BUFFER_BINDINGS, resource.maxAtomicCounterBindings);

	context.Get(GL_MAX_VERTEX_ATOMIC_COUNTER_BUFFERS, resource.maxVertexAtomicCounterBuffers);
	context.Get(GL_MAX_TESS_CONTROL_ATOMIC_COUNTER_BUFFERS, resource.maxTessControlAtomicCounterBuffers);
	context.Get(GL_MAX_TESS_EVALUATION_ATOMIC_COUNTER_BUFFERS, resource.maxTessEvaluationAtomicCounterBuffers);
	context.Get(GL_MAX_GEOMETRY_ATOMIC_COUNTER_BUFFERS, resource.maxGeometryAtomicCounterBuffers);
	context.Get(GL_MAX_FRAGMENT_ATOMIC_COUNTER_BUFFERS, resource.maxFragmentAtomicCounterBuffers);
	context.Get(GL_MAX_COMBINED_ATOMIC_COUNTER_BUFFERS, resource.maxCombinedAtomicCounterBuffers);
	context.Get(GL_MAX_ATOMIC_COUNTER_BUFFER_SIZE, resource.maxAtomicCounterBufferSize);
	context.Get(GL_MAX_TRANSFORM_FEEDBACK_BUFFERS, resource.maxTransformFeedbackBuffers);
	context.Get(GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS, resource.maxTransformFeedbackInterleavedComponents);
	context.Get(GL_MAX_CULL_DISTANCES, resource.maxCullDistances);
	context.Get(GL_MAX_COMBINED_CLIP_AND_CULL_DISTANCES, resource.maxCombinedClipAndCullDistances);
	context.Get(GL_MAX_SAMPLES, resource.maxSamples);

	// TODO: Write to resource.limits

	return resource;
}
