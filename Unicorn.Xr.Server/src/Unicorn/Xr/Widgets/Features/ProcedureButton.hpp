#ifndef Unicorn_Xr_Widgets_Features_ProcedureButton_hpp
#define Unicorn_Xr_Widgets_Features_ProcedureButton_hpp

#include <functional>

#include "Sources/StorageSource.hpp"
#include "../ButtonBase.hpp"
#include "Feature.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Widgets
	{
		namespace Features
		{
			class ProcedureButton :
				public Feature<std::function<void ()>>
			{
				public:
					ProcedureButton();
					ProcedureButton(const Utils::Text::utf8 &name);
					ProcedureButton(const Utils::Text::utf8 &name, const std::shared_ptr<Source<std::function<void ()>>> &source);
					ProcedureButton(const Utils::Text::utf8 &name, const std::function<void ()> &value);

					template <typename U>
					ProcedureButton(const Utils::Text::utf8 &name, const std::shared_ptr<Source<U>> &source) :
						ProcedureButton(name, std::make_shared<Sources::AdapterSource<std::function<void ()>>>(source))
					{
					}

					virtual ~ProcedureButton() = default;

					Flow::ContentLinearPosition GetZAlignment() const;
					void SetZAlignment(Flow::ContentLinearPosition zAlignment);

					bool GetIsAutoSizedArea() const;
					void SetIsAutoSizedArea(bool autoSizedArea);
					bool GetIsAutoSizedDepth() const;
					void SetIsAutoSizedDepth(bool autoSizedDepth);

					const std::shared_ptr<Widget> &GetFaceWidget() const;
					void SetFaceWidget(const std::shared_ptr<Widget> &faceWidget);
				private:
					boost::signals2::scoped_connection mSizePreferredChangedConnection;
					boost::signals2::scoped_connection mPressedConnection;
					std::shared_ptr<ButtonBase> mButtonBase;

					virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			};
		}
	}
}
}

#endif
