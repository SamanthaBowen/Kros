#ifndef Kros_XrUi_Scenes_Renderer_hpp
#define Kros_XrUi_Scenes_Renderer_hpp

#include <memory>

#include "../SamplerHandle.hpp"
#include "../Images/ImageHandle.hpp"

namespace Kros::XrUi::Scenes
{
	class Renderer
	{
		public:
			static Renderer* GetInstance();
			static void SetInstance(std::unique_ptr<Renderer> instance);

			virtual ~Renderer() = default;

			virtual ImageHandle MakeImage(Image image) = 0;
			virtual DynamicImageHandle MakeDynamicImage(ImageFormat format, bool writeOnly = false) = 0;
			DynamicImageHandle MakeDynamicImage(size_t width, size_t height, ElementFormat pixelFormat, bool writeOnly = false);

			virtual SamplerHandle MakeSampler() = 0;
		private:
			static std::unique_ptr<Renderer> sInstance;
	};

	inline DynamicImageHandle Renderer::MakeDynamicImage(size_t width, size_t height, ElementFormat pixelFormat, bool writeOnly)
	{
		return MakeDynamicImage({ { width, height }, pixelFormat }, writeOnly);
	}
}

#endif
