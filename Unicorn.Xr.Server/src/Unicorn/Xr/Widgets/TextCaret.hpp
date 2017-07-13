#ifndef Unicorn_Xr_Widgets_TextCaret_hpp
#define Unicorn_Xr_Widgets_TextCaret_hpp

#include <memory>

#include <boost/qvm/vec.hpp>

#include <Unicorn/Utils/Text/any_text.hpp>
#include <Unicorn/Utils/Text/any_text_iterator.hpp>

#include "Widget.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Parts/Cube.hpp"
#include "Unicorn/Xr/Viewers/Viewer.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextSelection;

	namespace Features
	{
		class TextFeatureBase;
	}

	class TextCaret :
		public Widget
	{
		friend class TextSelection;

		public:
			enum class Unit
			{
				Character = 1,	// Left/Right,   Up/Down
				Page = 2,		//    ?/?    , PgUp/PgDown
				Document = 3,   // Home/End  ,    ?/?
			};

			TextCaret(const std::shared_ptr<Viewers::Viewer> &viewer, const std::shared_ptr<Features::TextFeatureBase> &textFeature);

			std::shared_ptr<Viewers::Viewer> GetViewer() const;
			Utils::Text::any_text_iterator GetTextPosition() const;

			void MoveTo(const boost::qvm::vec<double, 3> &spacePosition);
			void MoveTo(const Utils::Text::any_text_iterator &textPosition);
			void Move(Flow::ContentDirection direction, Unit unit = Unit::Character);
			void Offset(Utils::Text::segment_type segmentType, ssize_t amount);
			void Align(Utils::Text::segment_type segmentType);
			void Delete(Flow::ContentDirection direction, Unit unit);
			void Insert(const Utils::Text::any_text &text);

			std::shared_ptr<TextSelection> GetAttachedSelection() const;
			void StartAttachedSelection();
			void StopAttachedSelection();
		protected:
			virtual void HandleThemeChanged() override;
		private:
			std::shared_ptr<Viewers::Viewer> mViewer;
			std::shared_ptr<Features::TextFeatureBase> mText;
			Utils::Text::any_text_iterator mTextPosition;
			std::shared_ptr<Parts::Cube> mCube;
			std::shared_ptr<TextSelection> mSelection;

			void OnTextPositionChanged();
			void UpdateCube();
	};
}
}
}

#include "TextSelection.hpp"

#endif
