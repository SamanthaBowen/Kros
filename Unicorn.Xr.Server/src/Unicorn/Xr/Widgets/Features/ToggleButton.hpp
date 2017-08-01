#ifndef Unicorn_Xr_Widgets_Features_ToggleButton_hpp
#define Unicorn_Xr_Widgets_Features_ToggleButton_hpp

#include <functional>

#include "Feature.hpp"
#include "Sources/StorageSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Widgets
	{
		namespace Features
		{
			class ToggleButton :
				public Feature<bool>
			{
				public:
					ToggleButton();
					ToggleButton(const Utils::Text::utf8 &name);
					ToggleButton(const Utils::Text::utf8 &name, const std::shared_ptr<Source<bool>> &source);
					ToggleButton(const Utils::Text::utf8 &name, bool value);

					template <typename U>
					ToggleButton(const Utils::Text::utf8 &name, const std::shared_ptr<Source<U>> &source) :
						ToggleButton(name, std::make_shared<Sources::AdapterSource<bool>>(source))
					{
					}

					virtual ~ToggleButton() = default;

					Flow::ContentLinearPosition GetZAlignment() const;
					void SetZAlignment(Flow::ContentLinearPosition zAlignment);

					bool GetIsAutoSizedArea() const;
					void SetIsAutoSizedArea(bool autoSizedArea);
					bool GetIsAutoSizedDepth() const;
					void SetIsAutoSizedDepth(bool autoSizedDepth);

					const std::shared_ptr<Widget> &GetFaceWidget() const;
					void SetFaceWidget(const std::shared_ptr<Widget> &faceWidget);
				private:
					std::shared_ptr<ButtonBase> mButtonBase;
					boost::signals2::scoped_connection mSizePreferredChangedConnection;
					boost::signals2::scoped_connection mPressedConnection;
					boost::signals2::scoped_connection mReleasedConnection;

					virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
					virtual void HandleThemeChanged() override;
					virtual void HandleValueChanged(boost::optional<const bool &> oldValue, boost::optional<const bool &> newValue) override;
			};
		}
	}
}
}

#endif
