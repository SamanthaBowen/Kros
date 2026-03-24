/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Widgets_Features_detail_SourceTextIterator_hpp
#define Kros_XrUi_Widgets_Features_detail_SourceTextIterator_hpp

#include <memory>
#include <boost/signals2/connection.hpp>

#include <Kros/Utils/Text/segment_type.hpp>

#include "Kros/XrUi/Sources/Source.hpp"

namespace Kros
{
namespace XrUi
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
					Sources::Source<Text> *Source;
					Text Cache;
				private:
					boost::signals2::scoped_connection mSourceValueChanged;
				public:
					CachedSource(Sources::Source<Text> *source) :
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

					void Recache()
					{
						Cache = Source->GetValue();
					}
			};

			mutable std::shared_ptr<CachedSource> mCachedSource;
			mutable TextIter mCachedIterator;
			size_t mCodeUnitIndex;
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

			void HandleValueChanged()
			{
				size_t length = mCachedSource->Cache.length(Utils::Text::segment_type::CodeUnit);

				if (mCodeUnitIndex > length)
					mCodeUnitIndex = length;

				// Cache reset, so must the iterator.
				ResetIterator();
			}

			void ResetIterator() const
			{
				mCachedIterator =
					mCachedSource->Cache.begin().offset
					(
						Utils::Text::segment_type::CodeUnit,
						mCodeUnitIndex
					);
			}
		public:
			static SourceTextIterator begin(Sources::Source<Text> *source)
			{
				return SourceTextIterator(source);
			}

			static SourceTextIterator end(Sources::Source<Text> *source)
			{
				return SourceTextIterator(source, true);
			}

			explicit SourceTextIterator(Sources::Source<Text> *source, bool end = false) :
				mCachedSource(std::make_shared<CachedSource>(source)),
				mCachedIterator(end ? mCachedSource->Cache.end() : mCachedSource->Cache.begin()),
				mCodeUnitIndex(mCachedIterator.get_codeunit_index())
			{
				mSourceValueChanged =
					mCachedSource->Source->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							HandleValueChanged();
						}
					);
			}

			SourceTextIterator(const SourceTextIterator &other) :
				mCachedSource(other.mCachedSource),
				mCachedIterator(other.mCachedIterator),
				mCodeUnitIndex(other.mCodeUnitIndex)
			{
				mSourceValueChanged =
					mCachedSource->Source->AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							HandleValueChanged();
						}
					);
			}

			explicit operator TextIter() const
			{
				return mCachedIterator;
			}

			bool operator ==(const SourceTextIterator &rhs) const
			{
				if (SameSource(rhs))
					return mCachedIterator == rhs.mCachedIterator;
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
					return mCachedIterator < rhs.mCachedIterator;
				else
					return false;
			}

			bool operator <=(const SourceTextIterator &rhs) const
			{
				if (SameSource(rhs))
					return mCachedIterator <= rhs.mCachedIterator;
				else
					return false;
			}

			char32_t get_codepoint() const
			{
				return mCachedIterator.get_codepoint();
			}

			Text get_character() const
			{
				return mCachedIterator.get_character();
			}

			Text get_line() const
			{
				return mCachedIterator.get_line();
			}

			SourceTextIterator &offset(Utils::Text::segment_type type, ssize_t amount)
			{
				mCachedIterator.offset(type, amount);
				mCodeUnitIndex = mCachedIterator.get_codeunit_index();

				return *this;
			}

			SourceTextIterator &align(Utils::Text::segment_type type)
			{
				mCachedIterator.align(type);
				mCodeUnitIndex = mCachedIterator.get_codeunit_index();
				return *this;
			}

			size_t get_codeunit_index() const
			{
				return mCachedIterator.get_codeunit_index();
			}

			size_t get_codepoint_index() const
			{
				return mCachedIterator.get_codepoint_index();
			}

			size_t get_character_index() const
			{
				return mCachedIterator.get_character_index();
			}

			size_t get_line_index() const
			{
				return mCachedIterator.get_line_index();
			}

			size_t get_linechar_index() const
			{
				return mCachedIterator.get_linechar_index();
			}

			void Recache()
			{
				mCachedSource->Recache();

				size_t length = mCachedSource->Cache.length(Utils::Text::segment_type::CodeUnit);

				if (mCodeUnitIndex > length)
					mCodeUnitIndex = length;

				// Cache reset, so must the iterator.
				ResetIterator();
			}
	};
}
}
}
}
}

#endif
