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

// Context
DEFINE_ORIGINAL_GL(DebugMessageCallback);
DEFINE_ORIGINAL_GL(DebugMessageControl);
DEFINE_ORIGINAL_GL(GetGraphicsResetStatus);

// Error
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
