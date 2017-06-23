#ifndef Unicorn_Xr_Widgets_Features_Label_hpp
#define Unicorn_Xr_Widgets_Features_Label_hpp

#include "Utils/Text/unicode.hpp"

#include "../../ContentAlignment.hpp"
#include "../../ContentDirection.hpp"

#include "../../detail/MovableText.hpp"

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
				public Feature<Utils::Text::utf8>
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

					ContentAlignment GetAlignment() const;
					void SetAlignment(const ContentAlignment &alignment);

					double GetCharacterHeight() const;
					void SetCharacterHeight(double characterHeight);

					ContentDirection GetDirection() const;
					void SetDirection(const ContentDirection &direction);

					OverflowMode GetOverflowMode() const;
					void SetOverflowMode(OverflowMode overflowMode);
				private:
					boost::signals2::scoped_connection mValueChangedConnection;
					boost::signals2::scoped_connection mSizeChangedConnection;
					boost::signals2::scoped_connection mThemeChangedConnection;
					Ogre::SceneNode *mInnerSceneNode;
					std::unique_ptr<detail::MovableText> mOgreText;

					Sources::WrapperSource<ContentAlignment> mAlignmentSource;
					Sources::WrapperSource<double> mCharacterHeightSource;
					Sources::WrapperSource<ContentDirection> mDirectionSource;
					Sources::WrapperSource<OverflowMode> mOverflowModeSource;

					virtual void HandleSceneChanged() override;
					void HandleValueChanged(boost::optional<const Utils::Text::utf8 &> value);
					void HandleSizeChanged(const boost::qvm::vec<double, 3> &size);
					void HandleThemeChanged(detail::Theme *theme);

					void UpdateAlignmentAll();
					void UpdateAlignmentExternalOnly();
					void UpdateOverflow();
			};
		}
	}
}
}

#endif
