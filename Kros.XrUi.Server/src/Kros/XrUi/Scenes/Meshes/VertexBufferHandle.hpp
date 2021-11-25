#ifndef Krox_XrUi_Scenes_Meshes_VertexBufferHandle_hpp
#define Krox_XrUi_Scenes_Meshes_VertexBufferHandle_hpp

#include <memory>

#include "Kros/XrUi/Scenes/Elements/ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	class Renderer;
	class VertexBufferImpl;

	class VertexBufferHandle
	{
		friend Scenes::Renderer;

		public:
			VertexBufferHandle() = default;
			VertexBufferHandle(std::nullptr_t other);

			explicit operator bool() const;
			VertexBufferHandle& operator =(std::nullptr_t rhs);

			size_t hash_code() const;
		private:
			std::shared_ptr<VertexBufferImpl> mImpl;

			VertexBufferHandle(std::shared_ptr<VertexBufferImpl> impl);

			void assign(std::nullptr_t rhs);
	};

	class VertexBufferImpl
	{
		public:
			virtual ~VertexBufferImpl() = default;
	};

	inline VertexBufferHandle::VertexBufferHandle(std::nullptr_t other) :
		VertexBufferHandle()
	{
	}

	inline VertexBufferHandle& VertexBufferHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}
}

#endif
