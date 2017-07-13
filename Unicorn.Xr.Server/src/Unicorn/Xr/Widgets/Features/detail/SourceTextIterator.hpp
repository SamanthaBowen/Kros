#ifndef Unicorn_Xr_Widgets_Features_detail_SourceTextIterator_hpp
#define Unicorn_Xr_Widgets_Features_detail_SourceTextIterator_hpp

#include <memory>
#include <boost/signals2/connection.hpp>

#include "Unicorn/Xr/Widgets/Features/Source.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
namespace detail
{
	template <typename Text, typename TextIter = typename Text::text_iterator>
	class SourceTextIterator
	{
		private:
			Source<Text> *mSource;
			Text mCache;
			TextIter mIterator;
			boost::signals2::scoped_connection mSourceValueChanged;
		public:
			static SourceTextIterator begin(Source<Text> *source)
			{
				return SourceTextIterator(source);
			}

			static SourceTextIterator end(Source<Text> *source)
			{
				return SourceTextIterator(source, true);
			}

			SourceTextIterator(Source<Text> *source, bool end = false) :
				mSource(source),
				mCache(mSource->GetValue()),
				mIterator(end ? mCache.end() : mCache.begin())
			{
				mSourceValueChanged =
					source->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							mCache = mSource->GetValue();

							mIterator =
								mCache.begin().offset
								(
									Utils::Text::segment_type::CodeUnit,
									mIterator.get_codeunit_index()
								);
						}
					);
			}

			SourceTextIterator(const SourceTextIterator &other) :
				mSource(other.mSource),
				mCache(other.mCache),
				mIterator(mCache.begin().offset(Utils::Text::segment_type::CodeUnit, other.mIterator.get_codeunit_index()))
			{
				mSourceValueChanged =
					mSource->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							mCache = mSource->GetValue();

							mIterator =
								mCache.begin().offset
								(
									Utils::Text::segment_type::CodeUnit,
									mIterator.get_codeunit_index()
								);
						}
					);
			}

			bool operator ==(const SourceTextIterator &rhs) const
			{
				return
					(mSource == rhs.mSource) &&
					(mIterator == rhs.mIterator);
			}

			bool operator !=(const SourceTextIterator &rhs) const
			{
				return !(*this == rhs);
			}

			bool operator <(const SourceTextIterator &rhs) const
			{
				return
					(mSource == rhs.mSource) &&
					(mIterator < rhs.mIterator);
			}

			bool operator <=(const SourceTextIterator &rhs) const
			{
				return
					(mSource == rhs.mSource) &&
					(mIterator <= rhs.mIterator);
			}

			char32_t get_codepoint() const
			{
				return mIterator.get_codepoint();
			}

			Text get_character() const
			{
				return mIterator.get_character();
			}

			Text get_line() const
			{
				return mIterator.get_line();
			}

			SourceTextIterator &offset(Utils::Text::segment_type type, ssize_t amount)
			{
				mIterator.offset(type, amount);
				return *this;
			}

			SourceTextIterator &align(Utils::Text::segment_type type)
			{
				mIterator.align(type);
				return *this;
			}

			size_t get_codeunit_index() const
			{
				return mIterator.get_codeunit_index();
			}

			size_t get_codepoint_index() const
			{
				return mIterator.get_codepoint_index();
			}

			size_t get_character_index() const
			{
				return mIterator.get_character_index();
			}

			size_t get_line_index() const
			{
				return mIterator.get_line_index();
			}

			size_t get_linechar_index() const
			{
				return mIterator.get_linechar_index();
			}
	};
}
}
}
}
}

#endif
