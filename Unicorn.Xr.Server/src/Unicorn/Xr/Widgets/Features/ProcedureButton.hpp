#ifndef Unicorn_Xr_Widgets_Features_ProcedureButton_hpp
#define Unicorn_Xr_Widgets_Features_ProcedureButton_hpp

#include <functional>

#include "Feature.hpp"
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
				public Feature<std::function<void ()>>
				// TODO: public WrapperFeature<std::function<void ()>, ButtonBase>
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

					const std::shared_ptr<Widget> &GetFaceWidget() const;
					void SetFaceWidget(const std::shared_ptr<Widget> &faceWidget);
				private:
					std::shared_ptr<ButtonBase> mButtonBase;
					boost::signals2::scoped_connection mSizeMinimumChangedConnection;
					boost::signals2::scoped_connection mSizeMaximumChangedConnection;
					boost::signals2::scoped_connection mSizePreferredChangedConnection;
					boost::signals2::scoped_connection mPressedConnection;
					boost::signals2::scoped_connection mReleasedConnection;

					virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
					virtual void HandleThemeChanged() override;
			};
		}
	}
}
}

#endif
