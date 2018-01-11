#ifndef Unicorn_Xr_Viewers_Openvr_OpenvrTrackedEntity_hpp
#define Unicorn_Xr_Viewers_Openvr_OpenvrTrackedEntity_hpp

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Viewers
{
	class OpenvrSimulatorViewer;

	namespace Openvr
	{
		class OpenvrTrackedEntity :
			public Entity
		{
			friend class Viewers::OpenvrSimulatorViewer;

			protected:
				std::weak_ptr<OpenvrSimulatorViewer> mViewer;
				uint32_t mIndex;

				OpenvrTrackedEntity(const std::shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index);
				OpenvrTrackedEntity(const Utils::Text::utf8 &name, const std::shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index);
			private:
				virtual void Update();
		};
	}
}
}
}

#endif
