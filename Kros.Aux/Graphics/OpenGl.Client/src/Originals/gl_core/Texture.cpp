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

#include "Texture.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_core:: name) gl_core::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_core:: name)> >("gl" #name)

// General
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

// Image
DEFINE_ORIGINAL_GL(GetCompressedTexImage);
DEFINE_ORIGINAL_GL(GetnCompressedTexImage);
DEFINE_ORIGINAL_GL(GetTexImage);
DEFINE_ORIGINAL_GL(GetnTexImage);
DEFINE_ORIGINAL_GL(CompressedTexImage1D);
DEFINE_ORIGINAL_GL(CompressedTexImage2D);
DEFINE_ORIGINAL_GL(CompressedTexImage3D);
DEFINE_ORIGINAL_GL(CopyTexImage1D);
DEFINE_ORIGINAL_GL(CopyTexImage2D);
DEFINE_ORIGINAL_GL(TexImage1D);
DEFINE_ORIGINAL_GL(TexImage2D);
DEFINE_ORIGINAL_GL(TexImage3D);

// Sub Image
DEFINE_ORIGINAL_GL(CompressedTexSubImage1D);
DEFINE_ORIGINAL_GL(CompressedTexSubImage2D);
DEFINE_ORIGINAL_GL(CompressedTexSubImage3D);
DEFINE_ORIGINAL_GL(CopyTexSubImage1D);
DEFINE_ORIGINAL_GL(CopyTexSubImage2D);
DEFINE_ORIGINAL_GL(CopyTexSubImage3D);
DEFINE_ORIGINAL_GL(TexSubImage1D);
DEFINE_ORIGINAL_GL(TexSubImage2D);
DEFINE_ORIGINAL_GL(TexSubImage3D);

// Samplers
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

// Storage
DEFINE_ORIGINAL_GL(TexStorage2D);
DEFINE_ORIGINAL_GL(TexStorage3D);
