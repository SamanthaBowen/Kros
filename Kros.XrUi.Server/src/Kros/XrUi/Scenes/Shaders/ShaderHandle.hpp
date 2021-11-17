#ifndef Kros_XrUi_Scenes_Shaders_ShaderHandle_hpp
#define Kros_XrUi_Scenes_Shaders_ShaderHandle_hpp

#include <memory>

#include "ShaderStage.hpp"

namespace Kros::XrUi::Scenes
{
	class Renderer;
	class ShaderImpl;

	class ShaderHandle
	{
		friend Renderer;

		public:
			ShaderHandle() = default;
			ShaderHandle(std::nullptr_t);
			ShaderHandle(std::shared_ptr<ShaderImpl> impl);

			ShaderStage GetStage() const;
		private:
			std::shared_ptr<ShaderImpl> mImpl;
	};

	class ShaderImpl
	{
		friend ShaderHandle;

		public:
			ShaderImpl(ShaderStage stage);
			virtual ~ShaderImpl() = default;

			ShaderStage GetStage() const;
		private:
			ShaderStage mStage;
	};

	inline ShaderHandle::ShaderHandle(std::nullptr_t)
	{
	}

	inline ShaderHandle::ShaderHandle(std::shared_ptr<ShaderImpl> impl) :
		mImpl(std::move(impl))
	{
	}

	inline ShaderStage ShaderHandle::GetStage() const
	{
		return mImpl->GetStage();
	}

	inline ShaderImpl::ShaderImpl(ShaderStage stage) :
		mStage(stage)
	{
	}

	inline ShaderStage ShaderImpl::GetStage() const
	{
		return mStage;
	}
}

#endif
