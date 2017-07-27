#ifndef Unicorn_Xr_Widgets_Features_Label_hpp
#define Unicorn_Xr_Widgets_Features_Label_hpp

#include <Unicorn/Utils/Text/utf.hpp>

#include "TextFeature.hpp"
#include "Unicorn/Xr/detail/MovableText.hpp"
#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Feature.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace detail
	{
		class Theme;
	}

	namespace Widgets
	{
		namespace Features
		{
			class Label :
				public TextFeature<Utils::Text::utf8>
			{
				public:
					enum class OverflowMode
					{
						Scale,
						// TODO: Ellipsis,
					};

					Label();
					Label(const Utils::Text::utf8 &name);
					Label(const Utils::Text::utf8 &name, const std::shared_ptr<Source<Utils::Text::utf8>> &source);

					template <typename U>
					Label(const Utils::Text::utf8 &name, const std::shared_ptr<Source<U>> &source) :
						Label(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
					{
					}

					Label(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
					Label(const Utils::Text::utf8 &name, const Utils::Text::utf32 &value);

					virtual ~Label() = default;

					bool GetIsAutoSizedArea() const;
					void SetIsAutoSizedArea(bool autoSizedArea);
					bool GetIsAutoSizedDepth() const;
					void SetIsAutoSizedDepth(bool autoSizedDepth);

					virtual Utils::Text::any_text_iterator GetCaretTextPosition(const boost::qvm::vec<double, 3> &spacePosition) override;
					virtual boost::qvm::vec<double, 3> GetCaretSpacePosition(const Utils::Text::any_text_iterator &textPosition) const override;
					virtual double GetFontSize(const Utils::Text::any_text_iterator &textPosition) const override;
					virtual Flow::ContentFlow GetTextDirectionAt(const Utils::Text::any_text_iterator &textPosition) const override;

					Flow::ContentAlignment GetAlignment() const;
					void SetAlignment(const Flow::ContentAlignment &alignment);

					double GetCharacterHeight() const;
					void SetCharacterHeight(double characterHeight);

					Flow::ContentFlow GetSpecifiedTextFlow() const;
					Flow::ContentFlow GetTextFlow() const;
					void SetTextFlow(const Flow::ContentFlow &textFlow);

					OverflowMode GetOverflowMode() const;
					void SetOverflowMode(OverflowMode overflowMode);
				protected:
					std::unique_ptr<Xr::detail::MovableText> mOgreText;

					virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;

					virtual bool IsWritable() const override;
				private:
					Ogre::SceneNode *mInnerSceneNode;

					Sources::WrapperSource<Flow::ContentAlignment> mAlignmentSource;
					bool mIsAutoSizedArea;
					bool mIsAutoSizedDepth;
					Sources::WrapperSource<double> mCharacterHeightSource;
					Sources::WrapperSource<Flow::ContentFlow> mTextFlowSource;
					Sources::WrapperSource<OverflowMode> mOverflowModeSource;

					virtual void HandleSceneChanged() override;

					virtual void HandleValueChanged(boost::optional<const Utils::Text::utf8 &> oldValue, boost::optional<const Utils::Text::utf8 &> newValue) override;
					virtual void HandleThemeChanged() override;

					void UpdateAlignmentAll();
					void UpdateAlignmentExternalOnly();
					virtual void UpdateAutoSizing();
					void UpdateOverflow();
			};
		}
	}
}
}

#endif
