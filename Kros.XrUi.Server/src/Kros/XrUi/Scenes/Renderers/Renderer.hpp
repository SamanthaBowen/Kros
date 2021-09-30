#ifndef Kros_XrUi_Scenes_Renderer_hpp
#define Kros_XrUi_Scenes_Renderer_hpp

#include <memory>

#include "../RenderTarget.hpp"
#include "../RenderTargetHandle.hpp"
#include "../SamplerHandle.hpp"
#include "../Images/ImageHandle.hpp"

namespace Kros::XrUi::Scenes
{
	struct RenderTarget;

	class Renderer
	{
		public:
			static Renderer* GetInstance();
			static void SetInstance(std::unique_ptr<Renderer> instance);

			virtual ~Renderer() = default;

			virtual ImageHandle MakeImage(Image image) = 0;

			virtual DynamicImageHandle MakeDynamicImage
			(
				ImageFormat format,
				bool writeOnly = false, bool isAttachable = false
			) = 0;

			DynamicImageHandle MakeDynamicImage2d
			(
				size_t width, size_t height, ElementFormat pixelFormat,
				bool writeOnly = false, bool isAttachable = false
			);

			virtual RenderTargetHandle MakeRenderTarget(RenderTarget renderTarget) = 0;
			RenderTargetHandle MakeRenderTarget(DynamicImageHandle image);

			virtual SamplerHandle MakeSampler() = 0;
		private:
			static std::unique_ptr<Renderer> sInstance;
	};

	inline DynamicImageHandle Renderer::MakeDynamicImage2d
	(
		size_t width, size_t height, ElementFormat pixelFormat,
		bool writeOnly, bool isAttachable
	)
	{
		return MakeDynamicImage(Image2dFormat { pixelFormat, { width, height } }, writeOnly, isAttachable);
	}

	inline RenderTargetHandle Renderer::MakeRenderTarget(DynamicImageHandle image)
	{
		return MakeRenderTarget(RenderTarget{ { image } });
	}
}

#endif
