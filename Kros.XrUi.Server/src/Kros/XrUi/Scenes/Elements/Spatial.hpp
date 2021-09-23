#ifndef Kros_XrUi_Scenes_Elements_Spatial_hpp
#define Kros_XrUi_Scenes_Elements_Spatial_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/size_of.hpp>

#include "Attribute.hpp"
#include "ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct ElementTraits<boost::qvm::vec<T, 1>>
	{
		inline static const std::array<ElementFormatField, 1> Fields
		{
			ElementFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementFieldTraits<T>::Format }
		};
	};

	template <typename T>
	struct ElementTraits<boost::qvm::vec<T, 2>>
	{
		inline static const std::array<ElementFormatField, 2> Fields
		{
			ElementFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementFieldTraits<T>::Format },
			ElementFormatField { 1*Utils::size_of_in_bits<T>, Attribute::Y, ElementFieldTraits<T>::Format }
		};
	};

	template <typename T>
	struct ElementTraits<boost::qvm::vec<T, 3>>
	{
		inline static const std::array<ElementFormatField, 3> Fields
		{
			ElementFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementFieldTraits<T>::Format },
			ElementFormatField { 1*Utils::size_of_in_bits<T>, Attribute::Y, ElementFieldTraits<T>::Format },
			ElementFormatField { 2*Utils::size_of_in_bits<T>, Attribute::Z, ElementFieldTraits<T>::Format }
		};
	};

	template <typename T>
	struct ElementTraits<boost::qvm::vec<T, 4>>
	{
		inline static const std::array<ElementFormatField, 4> Fields
		{
			ElementFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementFieldTraits<T>::Format },
			ElementFormatField { 1*Utils::size_of_in_bits<T>, Attribute::Y, ElementFieldTraits<T>::Format },
			ElementFormatField { 2*Utils::size_of_in_bits<T>, Attribute::Z, ElementFieldTraits<T>::Format },
			ElementFormatField { 3*Utils::size_of_in_bits<T>, Attribute::W, ElementFieldTraits<T>::Format },
		};
	};
}

#endif
