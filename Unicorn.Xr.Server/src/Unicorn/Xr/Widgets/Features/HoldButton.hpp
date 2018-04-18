#ifndef Unicorn_Xr_Widgets_Features_HoldButton_hpp
#define Unicorn_Xr_Widgets_Features_HoldButton_hpp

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
			class HoldButton :
				public WrapperFeature<bool, ButtonBase>
			{
				public:
					HoldButton();
					HoldButton(const Utils::Text::utf8 &name);
					HoldButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<bool>> &source);

					template <typename U>
					HoldButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
						HoldButton(name, std::make_shared<Sources::AdapterSource<bool>>(source))
					{
					}

					virtual ~HoldButton() = default;

					const std::shared_ptr<Widget> &GetFaceWidget() const;
					void SetFaceWidget(const std::shared_ptr<Widget> &faceWidget);
				private:
					boost::signals2::scoped_connection mPressedConnection;
					boost::signals2::scoped_connection mReleasedConnection;

					virtual void HandleThemeChanged() override;
			};
		}
	}
}
}

#endif
