#ifndef Unicorn_Xr_Widgets_Features_ProcedureButton_hpp
#define Unicorn_Xr_Widgets_Features_ProcedureButton_hpp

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
				\brief A button that invokes a binded procedure when pressed.
			*/
			class ProcedureButton :
				public WrapperFeature<std::function<void ()>, ButtonBase>
			{
				public:
					ProcedureButton();
					ProcedureButton(const Utils::Text::utf8 &name);
					ProcedureButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<std::function<void ()>>> &source);
					ProcedureButton(const Utils::Text::utf8 &name, const std::function<void ()> &value);

					template <typename U>
					ProcedureButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
						ProcedureButton(name, std::make_shared<Sources::AdapterSource<std::function<void ()>>>(source))
					{
					}

					virtual ~ProcedureButton() = default;

					Widget *GetFaceWidget() const;
					void SetFaceWidget(Widget *faceWidget);
					void SetFaceWidget(std::shared_ptr<Widget> faceWidget);

					// TODO: MaxTravelSource
				protected:
					virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
				private:
					Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;

					boost::signals2::scoped_connection mPressedConnection;
					boost::signals2::scoped_connection mReleasedConnection;

					virtual void HandleThemeChanged() override;
			};
		}
	}
}
}

#endif
