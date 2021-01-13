#include "Unicorn/Utils/Text/any_text_iterator.hpp"

#include <iostream>
#include "Unicorn/Utils/Text/detail/any_text_iterator_impl.hpp"

using namespace Unicorn::Utils::Text;
using namespace Unicorn::Utils::Text::detail;

any_text_iterator::any_text_iterator(const any_text_iterator &other) :
	mImpl(other.mImpl)
{
}

any_text_iterator::any_text_iterator(any_text_iterator &&other) :
	mImpl(std::move(other.mImpl))
{
}

any_text_iterator::~any_text_iterator()
{
}

bool any_text_iterator::operator ==(const any_text_iterator &rhs) const
{
	return *mImpl == *rhs.mImpl;
}

bool any_text_iterator::operator !=(const any_text_iterator &rhs) const
{
	return *mImpl != *rhs.mImpl;
}

bool any_text_iterator::operator <(const any_text_iterator &rhs) const
{
	return *mImpl < *rhs.mImpl;
}

bool any_text_iterator::operator <=(const any_text_iterator &rhs) const
{
	return *mImpl <= *rhs.mImpl;
}

char32_t any_text_iterator::get_codepoint() const
{
	return mImpl->get_codepoint();
}

any_text any_text_iterator::get_character() const
{
	return mImpl->get_character();
}

any_text any_text_iterator::get_line() const
{
	return mImpl->get_line();
}

any_text_iterator &any_text_iterator::offset(segment_type type, ssize_t amount)
{
	mImpl->offset(type, amount);
	return *this;
}

any_text_iterator &any_text_iterator::align(segment_type type)
{
	mImpl->align(type);
	return *this;
}

size_t any_text_iterator::get_codeunit_index() const
{
	return mImpl->get_codeunit_index();
}

size_t any_text_iterator::get_codepoint_index() const
{
	return mImpl->get_codepoint_index();
}

size_t any_text_iterator::get_character_index() const
{
	return mImpl->get_character_index();
}

size_t any_text_iterator::get_line_index() const
{
	return mImpl->get_line_index();
}

size_t any_text_iterator::get_linechar_index() const
{
	return mImpl->get_linechar_index();
}

