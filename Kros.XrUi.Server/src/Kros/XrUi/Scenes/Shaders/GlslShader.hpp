#ifndef Kros_XrUi_Scenes_Shaders_GlslShader_hpp
#define Kros_XrUi_Scenes_Shaders_GlslShader_hpp

#include <Kros/Utils/Text/utf.hpp>

#include "ShaderStage.hpp"

namespace Kros::XrUi::Scenes
{
	struct GlslShader
	{
		public:
			ShaderStage Stage;
			Utils::Text::utf8 Code;

			GlslShader(ShaderStage stage);
	};

	inline GlslShader::GlslShader(ShaderStage stage) :
		Stage(stage)
	{
	}
}

#endif
