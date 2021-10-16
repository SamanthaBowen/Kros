#ifndef Kros_XrUi_Scenes_Topologies_TopologyHandle_hpp
#define Kros_XrUi_Scenes_Topologies_TopologyHandle_hpp

#include <memory>

#include "Kros/XrUi/Scenes/Elements/ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	class Renderer;

	class TopologyHandle
	{
		friend Scenes::Renderer;

		public:
			TopologyHandle() = default;
			TopologyHandle(std::nullptr_t other);

			explicit operator bool() const;
			TopologyHandle& operator =(std::nullptr_t rhs);

			size_t hash_code() const;
		private:
			std::shared_ptr<void> mImpl;

			TopologyHandle(std::shared_ptr<void> impl);

			void assign(std::nullptr_t rhs);
	};

	inline TopologyHandle::TopologyHandle(std::nullptr_t other) :
		TopologyHandle()
	{
	}

	inline TopologyHandle& TopologyHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}
}

#endif
