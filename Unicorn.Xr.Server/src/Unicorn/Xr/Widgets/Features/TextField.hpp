#ifndef Unicorn_Xr_Widgets_Features_TextField_hpp
#define Unicorn_Xr_Widgets_Features_TextField_hpp

#include "BasicTextFeature.hpp"

#include "Unicorn/Xr/detail/Parts/Bracket.hpp"
#include "Unicorn/Xr/detail/Parts/InsideOutCube.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	/*!
		\brief A text box that binds to text that can write to the text if permitted.
	*/
	class TextField :
		public BasicTextFeature
	{
		public:
			TextField();
			TextField(const Utils::Text::utf8 &name);
			TextField(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
			TextField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<Utils::Text::utf8>> &source);

			template <typename U>
			TextField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
				TextField(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
			{
			}
		protected:
			std::unique_ptr<Xr::detail::Parts::Bracket> mBracket00;
			std::unique_ptr<Xr::detail::Parts::Bracket> mBracket01;
			std::unique_ptr<Xr::detail::Parts::Bracket> mBracket10;
			std::unique_ptr<Xr::detail::Parts::Bracket> mBracket11;
			
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveTextFlowChanged(const Styling::Flow &oldTextFlow, const Styling::Flow &newTextFlow) override;
		private:
			std::unique_ptr<Xr::detail::Parts::InsideOutCube> mPaper;
			
			void UpdateBrackets();
	};
}

#endif
