#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ComputeDimension_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ComputeDimension_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class ComputeShaderStage;

	enum class ComputeDimensionName
	{
		X = 0,
		Y = 1,
		Z = 2
	};

	class ComputeDimension
	{
		friend class OpenGl::ComputeShaderStage;

		public:
			constexpr ComputeDimensionName GetName() const;

			GLint GetMaxWorkGroupCount() const;
			GLint GetMaxWorkGroupSize() const;
		private:
			ComputeDimensionName mName;

			constexpr ComputeDimension(ComputeDimensionName name);
	};

	constexpr inline ComputeDimension::ComputeDimension(ComputeDimensionName name) :
		mName(name)
	{
	}

	constexpr inline ComputeDimensionName ComputeDimension::GetName() const
	{
		return mName;
	}
}
}
}
}

#endif
