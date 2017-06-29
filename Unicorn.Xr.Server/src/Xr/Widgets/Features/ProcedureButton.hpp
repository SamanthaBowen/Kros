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

					Flow::ContentAlignment::LinearPosition GetZAlignment() const;
					void SetZAlignment(Flow::ContentAlignment::LinearPosition zAlignment);
				private:
					boost::signals2::scoped_connection mPressedConnection;
					std::shared_ptr<ButtonBase> mButtonBase;

					virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			};
		}
	}
}
}

#endif
