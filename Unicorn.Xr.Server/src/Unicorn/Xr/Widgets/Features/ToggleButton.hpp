#ifndef Unicorn_Xr_Widgets_Features_ToggleButton_hpp
#define Unicorn_Xr_Widgets_Features_ToggleButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Widgets
	{
		namespace Features
		{
			/*!
				\brief A button that toggles a binded boolean when pressed.
			*/
			class ToggleButton :
				public WrapperFeature<bool, ButtonBase>
			{
				public:
					ToggleButton();
					ToggleButton(const Utils::Text::utf8 &name);
					ToggleButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<bool>> &source);
					ToggleButton(const Utils::Text::utf8 &name, bool value);

					template <typename U>
					ToggleButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
						ToggleButton(name, std::make_shared<Sources::AdapterSource<bool>>(source))
					{
					}

					virtual ~ToggleButton() = default;

					Widget *GetFaceWidget() const;
					void SetFaceWidget(Widget *faceWidget);
					void SetFaceWidget(std::shared_ptr<Widget> faceWidget);

					// TODO: UntoggledMaxTravel and ToggledMaxTravel
				private:
					boost::signals2::scoped_connection mPressedConnection;
					boost::signals2::scoped_connection mReleasedConnection;

					virtual void HandleThemeChanged() override;
					virtual void HandleValueChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue) override;
			};
		}
	}
}
}

#endif
