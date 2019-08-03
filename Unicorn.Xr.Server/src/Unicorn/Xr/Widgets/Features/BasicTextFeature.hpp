#ifndef Unicorn_Xr_Widgets_Features_BasicTextFeature_hpp
#define Unicorn_Xr_Widgets_Features_BasicTextFeature_hpp

#include <Unicorn/Utils/Text/utf.hpp>

#include "TextFeature.hpp"
#include "Unicorn/Xr/detail/MovableText.hpp"
#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Feature.hpp"

namespace Unicorn::Xr
{
	namespace detail
	{
		class Theme;
	}

	namespace Widgets
	{
		namespace Features
		{
			class BasicTextFeature :
				public TextFeature<Utils::Text::utf8>
			{
				public:
					enum class OverflowMode
					{
						Scale,
						// TODO: Ellipsis,
					};

					BasicTextFeature(const Utils::Text::utf8 &name);
					BasicTextFeature(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
					BasicTextFeature(const Utils::Text::utf8 &name, const Utils::Text::utf32 &value);
					BasicTextFeature(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<Utils::Text::utf8>> &source);

					template <typename U>
					BasicTextFeature(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
						BasicTextFeature(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
					{
					}

					virtual ~BasicTextFeature() = default;

					virtual Utils::Text::any_text_iterator GetCaretTextPosition(const boost::qvm::vec<Geometry::Length, 3> &spacePosition) override;
					virtual boost::qvm::vec<Geometry::Length, 3> GetCaretSpacePosition(const Utils::Text::any_text_iterator &textPosition) const override;

					virtual Utils::Text::any_text_iterator GetOffsetTextPosition
					(
						const Utils::Text::any_text_iterator &textPosition,
						Flow::ContentDirection direction, Input::TextUnit unit
					) override;

					virtual Geometry::Length GetFontSize(const Utils::Text::any_text_iterator &textPosition) const override;
					virtual Flow::ContentFlow GetTextDirectionAt(const Utils::Text::any_text_iterator &textPosition) const override;

					Flow::ContentAlignment GetAlignment() const;
					void SetAlignment(const Flow::ContentAlignment &alignment);

					std::shared_ptr<Sources::Source<Geometry::Length>> GetCharacterHeightSource();
					void SetCharacterHeightSource(const std::shared_ptr<Sources::Source<Geometry::Length>> &source);
					void ResetCharacterHeightSource();
					Geometry::Length GetCharacterHeight() const;
					void SetCharacterHeight(Geometry::Length characterHeight);

					Flow::ContentFlow GetSpecifiedTextFlow() const;
					Flow::ContentFlow GetTextFlow() const;
					void SetTextFlow(const Flow::ContentFlow &textFlow);

					OverflowMode GetOverflowMode() const;
					void SetOverflowMode(OverflowMode overflowMode);
				protected:
					virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;

					// TODO: Add public TextColorSource and protected IsMultiline so this function can be private.
					Utils::locked_ptr<Xr::detail::MovableText> GetOgreText();
				private:
					std::shared_ptr<Sources::Source<Geometry::Length>> CreateDefaultCharacterHeightSource();

					Ogre::SceneNode *mOgreInner;
					std::unique_ptr<Xr::detail::MovableText> mOgreText;

					Sources::WrapperSource<Flow::ContentAlignment> mAlignmentSource;
					Sources::WrapperSource<Geometry::Length> mCharacterHeightSource;
					Sources::WrapperSource<Flow::ContentFlow> mTextFlowSource;
					Sources::WrapperSource<OverflowMode> mOverflowModeSource;

					void InitializeOgre();
					Utils::locked_ptr<Ogre::SceneNode> GetOgreInnerSceneNode() const;

					virtual void HandleValueChanged(const std::optional<Utils::Text::utf8> &oldValue, const std::optional<Utils::Text::utf8> &newValue) override;
					virtual void HandleThemeChanged() override;

					void UpdateAlignmentAll();
					void UpdateAlignmentExternalOnly();
					void UpdateOverflow();
			};
		}
	}
}

#endif
