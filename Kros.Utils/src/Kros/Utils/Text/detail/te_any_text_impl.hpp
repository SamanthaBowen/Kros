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

#ifndef Kros_Utils_Text_detail_te_any_text_impl_hpp
#define Kros_Utils_Text_detail_te_any_text_impl_hpp

#include <memory>
#include "any_text_impl.hpp"

namespace Kros::Utils::Text::detail
{
	template<typename Text>
	class te_any_text_impl :
		public any_text_impl
	{
		private:
			Text *mText;
			bool mDeleteText;
		public:
			te_any_text_impl(const Text &text) :
				mText(new Text(text)),
				mDeleteText(true)
			{
			}

			te_any_text_impl(Text &&text) :
				mText(new Text(std::move(text))),
				mDeleteText(true)
			{
			}

			te_any_text_impl(Text *text) :
				mText(text),
				mDeleteText(false)
			{
			}

			virtual ~te_any_text_impl()
			{
				if (mDeleteText)
					delete mText;
			}

			virtual any_text_impl *clone() const& override
			{
				return new te_any_text_impl(*this);
			}

			virtual any_text_impl *clone() && override
			{
				return new te_any_text_impl(std::move(*this));
			}

			virtual utf8 to_utf8() const override
			{
				return utf8(*mText);
			}

			virtual utf16 to_utf16() const override
			{
				return utf16(*mText);
			}

			virtual utf32 to_utf32() const override
			{
				return utf32(*mText);
			}

			virtual size_t length(segment_type segmentType) const override
			{
				return mText->length(segmentType);
			}

			virtual any_text_iterator begin() const override;
			virtual any_text_iterator end() const override;
			virtual any_text substr(const any_text_iterator &first, const any_text_iterator &last) const override;
			virtual any_text_iterator insert(const any_text_iterator &itr, const any_text &text) override;
			virtual any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last) override;
	};

	template<typename Text>
	class te_any_text_impl<const Text> :
		public const_any_text_impl
	{
		private:
			const Text *mText;
			bool mDeleteText;
		public:
			te_any_text_impl(const Text &text) :
				mText(new Text(text)),
				mDeleteText(true)
			{
			}

			te_any_text_impl(Text &&text) :
				mText(new Text(std::move(text))),
				mDeleteText(true)
			{
			}

			te_any_text_impl(const Text *text) :
				mText(text),
				mDeleteText(false)
			{
			}

			virtual ~te_any_text_impl()
			{
				if (mDeleteText)
					delete mText;
			}

			virtual const_any_text_impl *clone() const& override
			{
				return new te_any_text_impl(*this);
			}

			virtual const_any_text_impl *clone() && override
			{
				return new te_any_text_impl(std::move(*this));
			}

			virtual utf8 to_utf8() const override
			{
				return utf8(*mText);
			}

			virtual utf16 to_utf16() const override
			{
				return utf16(*mText);
			}

			virtual utf32 to_utf32() const override
			{
				return utf32(*mText);
			}

			virtual size_t length(segment_type segmentType) const override
			{
				return mText->length(segmentType);
			}

			virtual any_text_iterator begin() const override;
			virtual any_text_iterator end() const override;
			virtual any_text substr(const any_text_iterator &first, const any_text_iterator &last) const override;
	};
}

#include "Kros/Utils/Text/any_text_iterator.hpp"

namespace Kros::Utils::Text::detail
{
	template <typename Text>
	inline any_text_iterator te_any_text_impl<Text>::begin() const
	{
		return mText->begin();
	}

	template <typename Text>
	inline any_text_iterator te_any_text_impl<Text>::end() const
	{
		return mText->end();
	}

	template <typename Text>
	inline any_text te_any_text_impl<Text>::substr(const any_text_iterator &first, const any_text_iterator &last) const
	{
		return mText->substr(first.any_cast<typename Text::text_iterator>(), last.any_cast<typename Text::text_iterator>());
	}

	template <typename Text>
	inline any_text_iterator te_any_text_impl<Text>::insert(const any_text_iterator &itr, const any_text &text)
	{
		return mText->insert(itr.any_cast<typename Text::text_iterator>(), text);
	}

	template <typename Text>
	inline any_text_iterator te_any_text_impl<Text>::erase(const any_text_iterator &first, const any_text_iterator &last)
	{
		return mText->erase(first.any_cast<typename Text::text_iterator>(), last.any_cast<typename Text::text_iterator>());
	}

	template <typename Text>
	inline any_text_iterator te_any_text_impl<const Text>::begin() const
	{
		return mText->begin();
	}

	template <typename Text>
	inline any_text_iterator te_any_text_impl<const Text>::end() const
	{
		return mText->end();
	}

	template <typename Text>
	inline any_text te_any_text_impl<const Text>::substr(const any_text_iterator &first, const any_text_iterator &last) const
	{
		return mText->substr(first.any_cast<typename Text::text_iterator>(), last.any_cast<typename Text::text_iterator>());
	}
}

#endif
