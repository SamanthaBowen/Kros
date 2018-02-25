#include "gl_core.hpp"

#include "Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_core:: name) gl_core::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_core:: name)> >("gl" #name)

// Buffer Objects
DEFINE_ORIGINAL_GL(BindBuffer);
DEFINE_ORIGINAL_GL(BindBufferBase);
DEFINE_ORIGINAL_GL(BindBufferRange);
DEFINE_ORIGINAL_GL(BufferData);
DEFINE_ORIGINAL_GL(BufferStorage);
DEFINE_ORIGINAL_GL(BufferSubData);
DEFINE_ORIGINAL_GL(CopyBufferSubData);
DEFINE_ORIGINAL_GL(DeleteBuffers);
DEFINE_ORIGINAL_GL(FlushMappedBufferRange);
DEFINE_ORIGINAL_GL(GenBuffers);
DEFINE_ORIGINAL_GL(GetBufferPointerv);
DEFINE_ORIGINAL_GL(MapBuffer);
DEFINE_ORIGINAL_GL(MapBufferRange);
DEFINE_ORIGINAL_GL(UnmapBuffer);

// Enable
DEFINE_ORIGINAL_GL(Disable);
DEFINE_ORIGINAL_GL(Disablei);
DEFINE_ORIGINAL_GL(Enable);
DEFINE_ORIGINAL_GL(Enablei);
DEFINE_ORIGINAL_GL(IsEnabled);
DEFINE_ORIGINAL_GL(IsEnabledi);

DEFINE_ORIGINAL_GL(DebugMessageCallback);
DEFINE_ORIGINAL_GL(DebugMessageControl);
DEFINE_ORIGINAL_GL(Finish);
DEFINE_ORIGINAL_GL(Flush);

DEFINE_ORIGINAL_GL(GetError);

DEFINE_ORIGINAL_GL(BindFramebuffer);
DEFINE_ORIGINAL_GL(BlitFramebuffer);
DEFINE_ORIGINAL_GL(CheckFramebufferStatus);
DEFINE_ORIGINAL_GL(DeleteFramebuffers);
DEFINE_ORIGINAL_GL(DrawBuffer);
DEFINE_ORIGINAL_GL(DrawBuffers);
DEFINE_ORIGINAL_GL(FramebufferTexture);
DEFINE_ORIGINAL_GL(FramebufferTexture1D);
DEFINE_ORIGINAL_GL(FramebufferTexture2D);
DEFINE_ORIGINAL_GL(FramebufferTexture3D);
DEFINE_ORIGINAL_GL(FramebufferTextureLayer);
DEFINE_ORIGINAL_GL(GenFramebuffers);
DEFINE_ORIGINAL_GL(ReadBuffer);
DEFINE_ORIGINAL_GL(ReadPixels);

DEFINE_ORIGINAL_GL(GenRenderbuffers);
DEFINE_ORIGINAL_GL(DeleteRenderbuffers);
DEFINE_ORIGINAL_GL(BindRenderbuffer);
DEFINE_ORIGINAL_GL(FramebufferRenderbuffer);

DEFINE_ORIGINAL_GL(BlendEquationSeparate);
DEFINE_ORIGINAL_GL(BlendEquationSeparatei);
DEFINE_ORIGINAL_GL(BlendFunc);
DEFINE_ORIGINAL_GL(BlendFunci);
DEFINE_ORIGINAL_GL(BlendFuncSeparate);
DEFINE_ORIGINAL_GL(BlendFuncSeparatei);

DEFINE_ORIGINAL_GL(Clear);
DEFINE_ORIGINAL_GL(ClearColor);
DEFINE_ORIGINAL_GL(ClearDepth);
DEFINE_ORIGINAL_GL(ClearDepthf);
DEFINE_ORIGINAL_GL(ClearStencil);
DEFINE_ORIGINAL_GL(ColorMask);
DEFINE_ORIGINAL_GL(ColorMaski);
DEFINE_ORIGINAL_GL(DepthMask);
DEFINE_ORIGINAL_GL(StencilMask);
DEFINE_ORIGINAL_GL(StencilMaskSeparate);

DEFINE_ORIGINAL_GL(GetBooleanv);
DEFINE_ORIGINAL_GL(GetDoublev);
DEFINE_ORIGINAL_GL(GetFloatv);
DEFINE_ORIGINAL_GL(GetIntegerv);
DEFINE_ORIGINAL_GL(GetInteger64v);
DEFINE_ORIGINAL_GL(GetPointerv);
DEFINE_ORIGINAL_GL(GetString);
DEFINE_ORIGINAL_GL(GetBooleani_v);
DEFINE_ORIGINAL_GL(GetDoublei_v);
DEFINE_ORIGINAL_GL(GetFloati_v);
DEFINE_ORIGINAL_GL(GetIntegeri_v);
DEFINE_ORIGINAL_GL(GetInteger64i_v);
DEFINE_ORIGINAL_GL(GetStringi);

DEFINE_ORIGINAL_GL(ObjectLabel);
DEFINE_ORIGINAL_GL(ObjectPtrLabel);
DEFINE_ORIGINAL_GL(GetObjectLabel);
DEFINE_ORIGINAL_GL(GetObjectPtrLabel);

// Post Fragment
DEFINE_ORIGINAL_GL(BlendColor);
DEFINE_ORIGINAL_GL(DepthFunc);
DEFINE_ORIGINAL_GL(LogicOp);
DEFINE_ORIGINAL_GL(StencilFunc);
DEFINE_ORIGINAL_GL(StencilFuncSeparate);
DEFINE_ORIGINAL_GL(StencilOp);
DEFINE_ORIGINAL_GL(StencilOpSeparate);

// Program
DEFINE_ORIGINAL_GL(AttachShader);
DEFINE_ORIGINAL_GL(BindAttribLocation);
DEFINE_ORIGINAL_GL(BindFragDataLocation);
DEFINE_ORIGINAL_GL(BindFragDataLocationIndexed);
DEFINE_ORIGINAL_GL(CreateProgram);
DEFINE_ORIGINAL_GL(DeleteProgram);
DEFINE_ORIGINAL_GL(DetachShader);
DEFINE_ORIGINAL_GL(GetActiveUniform);
DEFINE_ORIGINAL_GL(GetAttachedShaders);
DEFINE_ORIGINAL_GL(GetAttribLocation);
DEFINE_ORIGINAL_GL(GetProgramiv);
DEFINE_ORIGINAL_GL(GetProgramInfoLog);
DEFINE_ORIGINAL_GL(GetUniformfv);
DEFINE_ORIGINAL_GL(GetUniformiv);
DEFINE_ORIGINAL_GL(GetUniformuiv);
DEFINE_ORIGINAL_GL(GetUniformdv);
DEFINE_ORIGINAL_GL(GetUniformLocation);
DEFINE_ORIGINAL_GL(LinkProgram);
DEFINE_ORIGINAL_GL(ProgramParameteri);
DEFINE_ORIGINAL_GL(TransformFeedbackVaryings);
DEFINE_ORIGINAL_GL(UseProgram);
DEFINE_ORIGINAL_GL(ValidateProgram);

// Program Uniforms
DEFINE_ORIGINAL_GL(ProgramUniform1f);
DEFINE_ORIGINAL_GL(ProgramUniform2f);
DEFINE_ORIGINAL_GL(ProgramUniform3f);
DEFINE_ORIGINAL_GL(ProgramUniform4f);
DEFINE_ORIGINAL_GL(ProgramUniform1i);
DEFINE_ORIGINAL_GL(ProgramUniform2i);
DEFINE_ORIGINAL_GL(ProgramUniform3i);
DEFINE_ORIGINAL_GL(ProgramUniform4i);
DEFINE_ORIGINAL_GL(ProgramUniform1ui);
DEFINE_ORIGINAL_GL(ProgramUniform2ui);
DEFINE_ORIGINAL_GL(ProgramUniform3ui);
DEFINE_ORIGINAL_GL(ProgramUniform4ui);
DEFINE_ORIGINAL_GL(ProgramUniform1fv);
DEFINE_ORIGINAL_GL(ProgramUniform2fv);
DEFINE_ORIGINAL_GL(ProgramUniform3fv);
DEFINE_ORIGINAL_GL(ProgramUniform4fv);
DEFINE_ORIGINAL_GL(ProgramUniform1iv);
DEFINE_ORIGINAL_GL(ProgramUniform2iv);
DEFINE_ORIGINAL_GL(ProgramUniform3iv);
DEFINE_ORIGINAL_GL(ProgramUniform4iv);
DEFINE_ORIGINAL_GL(ProgramUniform1uiv);
DEFINE_ORIGINAL_GL(ProgramUniform2uiv);
DEFINE_ORIGINAL_GL(ProgramUniform3uiv);
DEFINE_ORIGINAL_GL(ProgramUniform4uiv);
DEFINE_ORIGINAL_GL(ProgramUniformMatrix2fv);
DEFINE_ORIGINAL_GL(ProgramUniformMatrix3fv);
DEFINE_ORIGINAL_GL(ProgramUniformMatrix4fv);

// Program Pipelines
DEFINE_ORIGINAL_GL(BindProgramPipeline);
DEFINE_ORIGINAL_GL(DeleteProgramPipelines);
DEFINE_ORIGINAL_GL(GenProgramPipelines);
DEFINE_ORIGINAL_GL(GetProgramPipelineiv);
DEFINE_ORIGINAL_GL(GetProgramPipelineInfoLog);
DEFINE_ORIGINAL_GL(UseProgramStages);
DEFINE_ORIGINAL_GL(ValidateProgramPipeline);

DEFINE_ORIGINAL_GL(CullFace);
DEFINE_ORIGINAL_GL(FrontFace);
DEFINE_ORIGINAL_GL(PointSize);
DEFINE_ORIGINAL_GL(PolygonMode);
DEFINE_ORIGINAL_GL(PolygonOffset);

// Queries
DEFINE_ORIGINAL_GL(BeginConditionalRender);
DEFINE_ORIGINAL_GL(BeginQuery);
DEFINE_ORIGINAL_GL(BeginQueryIndexed);
DEFINE_ORIGINAL_GL(DeleteQueries);
DEFINE_ORIGINAL_GL(EndConditionalRender);
DEFINE_ORIGINAL_GL(EndQuery);
DEFINE_ORIGINAL_GL(EndQueryIndexed);
DEFINE_ORIGINAL_GL(GenQueries);
DEFINE_ORIGINAL_GL(GetQueryiv);
DEFINE_ORIGINAL_GL(GetQueryIndexediv);
DEFINE_ORIGINAL_GL(GetQueryObjectiv);
DEFINE_ORIGINAL_GL(GetQueryObjectuiv);
DEFINE_ORIGINAL_GL(GetQueryObjecti64v);
DEFINE_ORIGINAL_GL(GetQueryObjectui64v);
DEFINE_ORIGINAL_GL(IsQuery);
DEFINE_ORIGINAL_GL(QueryCounter);

// Shaders
DEFINE_ORIGINAL_GL(CompileShader);
DEFINE_ORIGINAL_GL(CreateShader);
DEFINE_ORIGINAL_GL(DeleteShader);
DEFINE_ORIGINAL_GL(GetShaderiv);
DEFINE_ORIGINAL_GL(GetShaderSource);
DEFINE_ORIGINAL_GL(ShaderSource);

// Syncs
DEFINE_ORIGINAL_GL(ClientWaitSync);
DEFINE_ORIGINAL_GL(DeleteSync);
DEFINE_ORIGINAL_GL(FenceSync);
DEFINE_ORIGINAL_GL(GetSynciv);
DEFINE_ORIGINAL_GL(WaitSync);

// Textures

DEFINE_ORIGINAL_GL(ActiveTexture);
DEFINE_ORIGINAL_GL(BindTexture);
DEFINE_ORIGINAL_GL(DeleteTextures);
DEFINE_ORIGINAL_GL(GenTextures);
DEFINE_ORIGINAL_GL(GenerateMipmap);
DEFINE_ORIGINAL_GL(TexBuffer);
DEFINE_ORIGINAL_GL(PixelStoref);
DEFINE_ORIGINAL_GL(PixelStorei);

DEFINE_ORIGINAL_GL(GetTexParameterfv);
DEFINE_ORIGINAL_GL(GetTexParameteriv);
DEFINE_ORIGINAL_GL(TexParameterf);
DEFINE_ORIGINAL_GL(TexParameteri);
DEFINE_ORIGINAL_GL(GetTexLevelParameterfv);
DEFINE_ORIGINAL_GL(GetTexLevelParameteriv);

// Texture Image
DEFINE_ORIGINAL_GL(GetCompressedTexImage);
DEFINE_ORIGINAL_GL(GetTexImage);
DEFINE_ORIGINAL_GL(CompressedTexImage1D);
DEFINE_ORIGINAL_GL(CompressedTexImage2D);
DEFINE_ORIGINAL_GL(CompressedTexImage3D);
DEFINE_ORIGINAL_GL(CopyTexImage1D);
DEFINE_ORIGINAL_GL(CopyTexImage2D);
DEFINE_ORIGINAL_GL(TexImage1D);
DEFINE_ORIGINAL_GL(TexImage2D);
DEFINE_ORIGINAL_GL(TexImage3D);

// Texture Sub Image
DEFINE_ORIGINAL_GL(CompressedTexSubImage1D);
DEFINE_ORIGINAL_GL(CompressedTexSubImage2D);
DEFINE_ORIGINAL_GL(CompressedTexSubImage3D);
DEFINE_ORIGINAL_GL(CopyTexSubImage1D);
DEFINE_ORIGINAL_GL(CopyTexSubImage2D);
DEFINE_ORIGINAL_GL(CopyTexSubImage3D);
DEFINE_ORIGINAL_GL(TexSubImage1D);
DEFINE_ORIGINAL_GL(TexSubImage2D);
DEFINE_ORIGINAL_GL(TexSubImage3D);

DEFINE_ORIGINAL_GL(BindSampler);
DEFINE_ORIGINAL_GL(BindSamplers);
DEFINE_ORIGINAL_GL(DeleteSamplers);
DEFINE_ORIGINAL_GL(GenSamplers);
DEFINE_ORIGINAL_GL(IsSampler);
DEFINE_ORIGINAL_GL(SamplerParameterf);
DEFINE_ORIGINAL_GL(SamplerParameterfv);
DEFINE_ORIGINAL_GL(SamplerParameteri);
DEFINE_ORIGINAL_GL(SamplerParameteriv);
DEFINE_ORIGINAL_GL(SamplerParameterIiv);
DEFINE_ORIGINAL_GL(SamplerParameterIuiv);

DEFINE_ORIGINAL_GL(TexStorage2D);
DEFINE_ORIGINAL_GL(TexStorage3D);

// Transform Feedbacks
DEFINE_ORIGINAL_GL(BeginTransformFeedback);
DEFINE_ORIGINAL_GL(BindTransformFeedback);
DEFINE_ORIGINAL_GL(DeleteTransformFeedbacks);
DEFINE_ORIGINAL_GL(EndTransformFeedback);
DEFINE_ORIGINAL_GL(GenTransformFeedbacks);
DEFINE_ORIGINAL_GL(IsTransformFeedback);
DEFINE_ORIGINAL_GL(PauseTransformFeedback);
DEFINE_ORIGINAL_GL(ResumeTransformFeedback);

DEFINE_ORIGINAL_GL(BindVertexArray);
DEFINE_ORIGINAL_GL(BindVertexBuffer);
DEFINE_ORIGINAL_GL(DeleteVertexArrays);
DEFINE_ORIGINAL_GL(DisableVertexAttribArray);
DEFINE_ORIGINAL_GL(EnableVertexAttribArray);
DEFINE_ORIGINAL_GL(GenVertexArrays);
DEFINE_ORIGINAL_GL(VertexAttribBinding);
DEFINE_ORIGINAL_GL(VertexAttribFormat);
DEFINE_ORIGINAL_GL(VertexAttribIFormat);
DEFINE_ORIGINAL_GL(VertexAttribLFormat);
DEFINE_ORIGINAL_GL(VertexAttribPointer);
DEFINE_ORIGINAL_GL(VertexAttribIPointer);
DEFINE_ORIGINAL_GL(VertexAttribLPointer);

DEFINE_ORIGINAL_GL(DrawArrays);
DEFINE_ORIGINAL_GL(DrawArraysInstancedBaseInstance);
DEFINE_ORIGINAL_GL(DrawElements);
DEFINE_ORIGINAL_GL(DrawElementsBaseVertex);
DEFINE_ORIGINAL_GL(DrawRangeElements);
DEFINE_ORIGINAL_GL(DrawRangeElementsBaseVertex);

// Vertex Specification
DEFINE_ORIGINAL_GL(PrimitiveRestartIndex);
DEFINE_ORIGINAL_GL(ProvokingVertex);

DEFINE_ORIGINAL_GL(ClipControl);
DEFINE_ORIGINAL_GL(DepthRange);
DEFINE_ORIGINAL_GL(DepthRangef);
DEFINE_ORIGINAL_GL(DepthRangeIndexed);
DEFINE_ORIGINAL_GL(ScissorIndexed);
DEFINE_ORIGINAL_GL(ScissorIndexedv);
DEFINE_ORIGINAL_GL(ViewportIndexedf);
DEFINE_ORIGINAL_GL(ViewportIndexedfv);
