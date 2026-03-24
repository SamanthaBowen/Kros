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

#ifndef Kros_Utils_Text_detail_te_any_text_iterator_impl_hpp
#define Kros_Utils_Text_detail_te_any_text_iterator_impl_hpp

#include <memory>
#include "any_text_iterator_impl.hpp"

namespace Kros::Utils::Text
{
	class any_text_iterator;

	namespace detail
	{
		template<typename TextIter>
		class te_any_text_iterator_impl :
			public any_text_iterator_impl
		{
			public:
				TextIter mIter;

				te_any_text_iterator_impl(const TextIter &iter) :
					mIter(iter)
				{
				}

				te_any_text_iterator_impl(TextIter &&iter) :
					mIter(std::move(iter))
				{
				}

				virtual ~te_any_text_iterator_impl() = default;

				virtual any_text_iterator_impl *clone() const& override
				{
					return new te_any_text_iterator_impl<TextIter>(mIter);
				}

				virtual any_text_iterator_impl *clone() && override
				{
					return new te_any_text_iterator_impl<TextIter>(std::move(mIter));
				}

				virtual bool equals(const any_text_iterator_impl &rhs) const override
				{
					if (auto *rhsT = dynamic_cast<const te_any_text_iterator_impl *>(&rhs))
						return mIter == rhsT->mIter;
					else
						return false;
				}

				/*
				virtual bool not_equals(const any_text_iterator_impl &rhs) const override
				{
					if (auto *rhsT = dynamic_cast<const te_any_text_iterator_impl *>(&rhs))
						return mIter != rhsT->mIter;
					else
						return true;
				}
				*/

				virtual std::size_t hash_code() const override
				{
					return std::hash<size_t>()(mIter.get_codeunit_index());
				}

				virtual bool operator <(const any_text_iterator_impl &rhs) const override
				{
					if (auto *rhsT = dynamic_cast<const te_any_text_iterator_impl *>(&rhs))
						return mIter < rhsT->mIter;
					else
						return false;
				}

				virtual bool operator <=(const any_text_iterator_impl &rhs) const override
				{
					if (auto *rhsT = dynamic_cast<const te_any_text_iterator_impl *>(&rhs))
						return mIter <= rhsT->mIter;
					else
						return false;
				}

				virtual char32_t get_codepoint() const override
				{
					return mIter.get_codepoint();
				}

				virtual any_text get_character() const override;
				virtual any_text get_line() const override;

				virtual void offset(segment_type type, ssize_t amount) override
				{
					mIter.offset(type, amount);
				}

				virtual void align(segment_type type) override
				{
					mIter.align(type);
				}

				virtual size_t get_codeunit_index() const override
				{
					return mIter.get_codeunit_index();
				}

				virtual size_t get_codepoint_index() const override
				{
					return mIter.get_codepoint_index();
				}

				virtual size_t get_character_index() const override
				{
					return mIter.get_character_index();
				}

				virtual size_t get_line_index() const override
				{
					return mIter.get_line_index();
				}

				virtual size_t get_linechar_index() const override
				{
					return mIter.get_linechar_index();
				}

		};
	}
}

#include "Kros/Utils/Text/any_text.hpp"

namespace Kros::Utils::Text::detail
{
	template<typename TextIter>
	inline any_text detail::te_any_text_iterator_impl<TextIter>::get_character() const
	{
		return mIter.get_character();
	}

	template<typename TextIter>
	inline any_text detail::te_any_text_iterator_impl<TextIter>::get_line() const
	{
		return mIter.get_line();
	}
}

#endif
