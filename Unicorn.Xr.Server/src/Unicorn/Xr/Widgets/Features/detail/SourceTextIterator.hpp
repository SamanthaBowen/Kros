#ifndef Unicorn_Xr_Widgets_Features_detail_SourceTextIterator_hpp
#define Unicorn_Xr_Widgets_Features_detail_SourceTextIterator_hpp

#include <memory>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Utils/Text/segment_type.hpp>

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
			class CachedSource
			{
				public:
					Source<Text> *Source;
					Text Cache;
				private:
					boost::signals2::scoped_connection mSourceValueChanged;
				public:
					CachedSource(Features::Source<Text> *source) :
						Source(source),
						Cache(Source->GetValue())
					{
						mSourceValueChanged =
							Source->AddValueChangedHandler
							(
								[this](auto &&o, auto &&n)
								{
									Cache = *n;
								}
							);
					}
			};

			mutable std::shared_ptr<CachedSource> mCachedSource;
			mutable TextIter mIterator;
			boost::signals2::scoped_connection mSourceValueChanged;

			bool SameSource(const SourceTextIterator &rhs) const
			{
				if (mCachedSource->Source == rhs.mCachedSource->Source)
				{
					if (mCachedSource != rhs.mCachedSource)
					{
						mCachedSource = rhs.mCachedSource;
						ResetIterator();
					}

					return true;
				}
				else
					return false;
			}

			void ResetIterator() const
			{
				mIterator =
					mCachedSource->Cache.begin().offset
					(
						Utils::Text::segment_type::CodeUnit,
						mIterator.get_codeunit_index()
					);
			}
		public:
			static SourceTextIterator begin(Source<Text> *source)
			{
				return SourceTextIterator(source);
			}

			static SourceTextIterator end(Source<Text> *source)
			{
				return SourceTextIterator(source, true);
			}

			explicit SourceTextIterator(Source<Text> *source, bool end = false) :
				mCachedSource(std::make_shared<CachedSource>(source)),
				mIterator(end ? mCachedSource->Cache.end() : mCachedSource->Cache.begin())
			{
				mSourceValueChanged =
					mCachedSource->Source->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							// Cache reset, so must the iterator.
							ResetIterator();
						}
					);
			}

			SourceTextIterator(const SourceTextIterator &other) :
				mCachedSource(other.mCachedSource),
				mIterator(other.mIterator)
			{
				mSourceValueChanged =
					mCachedSource->Source->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							// Cache reset, so must the iterator.
							ResetIterator();
						}
					);
			}

			explicit operator TextIter() const
			{
				return mIterator;
			}

			bool operator ==(const SourceTextIterator &rhs) const
			{
				if (SameSource(rhs))
					return mIterator == rhs.mIterator;
				else
					return false;
			}

			bool operator !=(const SourceTextIterator &rhs) const
			{
				return !(*this == rhs);
			}

			bool operator <(const SourceTextIterator &rhs) const
			{
				if (SameSource(rhs))
					return mIterator < rhs.mIterator;
				else
					return false;
			}

			bool operator <=(const SourceTextIterator &rhs) const
			{
				if (SameSource(rhs))
					return mIterator <= rhs.mIterator;
				else
					return false;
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
