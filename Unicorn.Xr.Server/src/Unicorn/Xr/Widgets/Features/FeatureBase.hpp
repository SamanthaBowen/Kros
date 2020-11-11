#ifndef Unicorn_Xr_Widgets_Features_FeatureBase_hpp
#define Unicorn_Xr_Widgets_Features_FeatureBase_hpp

#include <memory>
#include <Unicorn/Aux/Editing/UndoRedoHistory.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	template <typename T>
	class Feature;

	//! \brief Base class of all Features.
	class FeatureBase :
		public Widget
	{
		// TODO: bool property ShareUndoRedoWithSuperfeature;

		template <typename T>
		friend class Features::Feature;

		private:
			std::weak_ptr<FeatureBase> mSuperfeature;
			std::shared_ptr<Aux::Editing::UndoRedoHistory> mUndoRedoHistory;
		protected:
			FeatureBase(const Utils::Text::utf8 &name);
			std::shared_ptr<Aux::Editing::UndoRedoHistory> GetUndoRedoHistory();
	};
}
}
}
}

#endif
