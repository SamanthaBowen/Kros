#ifndef Kros_XrUi_Commands_InsertDelta_hpp
#define Kros_XrUi_Commands_InsertDelta_hpp

#include <memory>

#include "UseFeatureDelta.hpp"
#include "Kros/XrUi/Widgets/Features/TextFeature.hpp"

namespace Kros::XrUi::Commands
{
	class InsertAtDelta :
		public UseFeatureDelta<Widgets::Features::TextFeatureBase>
	{
		public:
			InsertAtDelta(const Utils::Text::any_text &text, const Utils::Text::any_text_iterator &position);

			virtual void Apply() override;
			virtual void Unapply() override;
		private:
			Utils::Text::any_text mText;
			Utils::Text::any_text_iterator mPosition;
	};
}

#endif
