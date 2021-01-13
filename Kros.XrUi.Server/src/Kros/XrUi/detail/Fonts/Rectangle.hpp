#ifndef Kros_XrUi_detail_Fonts_Rectangle_hpp
#define Kros_XrUi_detail_Fonts_Rectangle_hpp

#include <boost/qvm/vec.hpp>

namespace Kros::XrUi::detail::Fonts
{
	template <typename T>
	struct Rectangle
	{
		T Left;
		T Bottom;
		T Right;
		T Top;

		const boost::qvm::vec<T, 2> GetSize() const;
	};

	template <typename T>
	const boost::qvm::vec<T, 2> Rectangle<T>::GetSize() const
	{
		return { Right - Left, Top - Bottom };
	}
}

#endif
