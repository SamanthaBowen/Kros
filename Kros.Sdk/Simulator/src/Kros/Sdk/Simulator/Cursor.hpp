#ifndef Kros_Sdk_Simulator_Cursor_hpp
#define Kros_Sdk_Simulator_Cursor_hpp

#include <Kros/XrUi/MovableEntity.hpp>
#include <Kros/XrUi/Scenes/Lighting/PointLight.hpp>

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::Sdk::Simulator
{
	//! \brief A 3D cursor Entity used by DesktopViewer.
	class Cursor :
		public XrUi::MovableEntity
	{
		public:
			enum class Mode
			{
				Normal,
				Push
			};

			Cursor();
			~Cursor();

			Mode GetMode() const;
			void SetMode(Mode mode);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Mode mMode;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
			std::unique_ptr<XrUi::Scenes::PointLight> mLight;

			void UpdateMaterial();
	};
}

#endif
