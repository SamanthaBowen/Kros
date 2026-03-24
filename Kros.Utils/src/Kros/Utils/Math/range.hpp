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

#ifndef Kros_Utils_Math_range_hpp
#define Kros_Utils_Math_range_hpp

#include <variant>

namespace Kros::Utils
{
	namespace detail
	{
		struct RangeWithNoLowerBound
		{
			public:
				template <typename U> inline constexpr bool LowerBoundContains(U&& obj) const { return true; }
			protected:
				inline constexpr bool operator ==(RangeWithNoLowerBound rhs) const { return true; }
		};
		
		template <typename T>
		struct RangeWithInclusiveLowerBound
		{
			public:
				T LowerBound;
				
				template <typename U> inline constexpr bool LowerBoundContains(U&& obj) const { return LowerBound <= obj; }
			protected:
				inline constexpr bool operator ==(RangeWithInclusiveLowerBound rhs) const { return LowerBound == rhs.LowerBound; }
		};
		
		template <typename T>
		struct RangeWithExclusiveLowerBound
		{
			public:
				T LowerBound;
				
				template <typename U> inline constexpr bool LowerBoundContains(U&& obj) const { return LowerBound < obj; }
			protected:
				inline constexpr bool operator ==(RangeWithExclusiveLowerBound rhs) const { return LowerBound == rhs.LowerBound; }
		};
		
		struct RangeWithNoUpperBound
		{
			public:
				template <typename U> inline constexpr bool UpperBoundContains(U&& obj) const { return true; }
			protected:
				inline constexpr bool operator ==(RangeWithNoUpperBound rhs) const { return true; }
		};
		
		template <typename T>
		struct RangeWithInclusiveUpperBound
		{
			public:
				T UpperBound;
				
				template <typename U> inline constexpr bool UpperBoundContains(U&& obj) const { return obj <= UpperBound; }
			protected:
				inline constexpr bool operator ==(RangeWithInclusiveUpperBound rhs) const { return UpperBound == rhs.UpperBound; }
		};
		
		template <typename T>
		struct RangeWithExclusiveUpperBound
		{
			public:
				T UpperBound;
				
				template <typename U> inline constexpr bool UpperBoundContains(U&& obj) const { return obj < UpperBound; }
			protected:
				inline constexpr bool operator ==(RangeWithExclusiveUpperBound rhs) const { return UpperBound == rhs.UpperBound; }
		};
		
		template <typename L, typename U>
		struct Range :
			public L, public U
		{
			inline constexpr bool operator ==(Range<L, U> rhs) const
			{
				return L::operator ==(rhs) and U::operator ==(rhs);
			}
			
			inline constexpr bool operator !=(Range<L, U> rhs) const
			{
				return !(*this == rhs);
			}
			
			template <typename V> inline constexpr bool Contains(V&& obj) const
			{
				return
					L::LowerBoundContains(obj) and U::UpperBoundContains(obj);
			}
		};
	}
	
	//! \brief Unbound Range
	struct rangeuu :
		public detail::Range<detail::RangeWithNoLowerBound, detail::RangeWithNoUpperBound>
	{
	};
	
	//! \brief Range with Inclusive Lower Bound
	template <typename T>
	struct rangeiu :
		public detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithNoUpperBound>
	{
		inline constexpr rangeiu(T lowerBound)
		{
			detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithNoUpperBound>::LowerBound = lowerBound;
		}
	};
	
	//! \brief Range with Exclusive Lower Bound
	template <typename T>
	struct rangeeu :
		public detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithNoUpperBound>
	{
		inline constexpr rangeeu(T lowerBound)
		{
			detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithNoUpperBound>::LowerBound = lowerBound;
		}
	};
	
	//! \brief Range with Inclusive Upper Bound
	template <typename T>
	struct rangeui :
		public detail::Range<detail::RangeWithNoLowerBound, detail::RangeWithInclusiveUpperBound<T>>
	{
		inline constexpr rangeui(T upperBound)
		{
			detail::Range<detail::RangeWithNoLowerBound, detail::RangeWithInclusiveUpperBound<T>>::UpperBound = upperBound;
		}
	};
	
	//! \brief Range with Inclusive Lower and Upper Bounds
	template <typename T>
	struct rangeii :
		public detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithInclusiveUpperBound<T>>
	{
		inline constexpr rangeii(T lowerBound, T upperBound)
		{
			detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithInclusiveUpperBound<T>>::LowerBound = lowerBound;
			detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithInclusiveUpperBound<T>>::UpperBound = upperBound;
		}
	};
	
	//! \brief Range with Exclusive Lower Bound and Inclusive Upper Bound
	template <typename T>
	struct rangeei :
		public detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithInclusiveUpperBound<T>>
	{
		inline constexpr rangeei(T lowerBound, T upperBound)
		{
			detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithInclusiveUpperBound<T>>::LowerBound = lowerBound;
			detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithInclusiveUpperBound<T>>::UpperBound = upperBound;
		}
	};
	
	//! \brief Range with Exclusive Upper Bound
	template <typename T>
	struct rangeue :
		public detail::Range<detail::RangeWithNoLowerBound, detail::RangeWithExclusiveUpperBound<T>>
	{
		inline constexpr rangeue(T upperBound)
		{
			detail::Range<detail::RangeWithNoLowerBound, detail::RangeWithExclusiveUpperBound<T>>::UpperBound = upperBound;
		}
	};
	
	//! \brief Range with Inclusive Lower Bound and Exclusive Upper Bound
	template <typename T>
	struct rangeie :
		public detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithExclusiveUpperBound<T>>
	{
		inline constexpr rangeie(T lowerBound, T upperBound)
		{
			detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithExclusiveUpperBound<T>>::LowerBound = lowerBound;
			detail::Range<detail::RangeWithInclusiveLowerBound<T>, detail::RangeWithExclusiveUpperBound<T>>::UpperBound = upperBound;
		}
	};
	
	//! \brief Range with Exclusive Lower and Upper Bounds
	template <typename T>
	struct rangeee :
		public detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithExclusiveUpperBound<T>>
	{
		inline constexpr rangeee(T lowerBound, T upperBound)
		{
			detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithExclusiveUpperBound<T>>::LowerBound = lowerBound;
			detail::Range<detail::RangeWithExclusiveLowerBound<T>, detail::RangeWithExclusiveUpperBound<T>>::UpperBound = upperBound;
		}
	};
	
	template <typename T>
	struct range :
		public
			std::variant
			<
				rangeuu, rangeiu<T>, rangeeu<T>,
				rangeui<T>, rangeii<T>, rangeei<T>,
				rangeue<T>, rangeie<T>, rangeee<T>
			>
	{
		template <typename U>
		inline constexpr bool Contains(U&& obj) const
		{
			return
				std::visit
				(
					[&obj](auto& r)
					{
						return r.Contains(obj);
					},
					(
						const std::variant
						<
							rangeuu, rangeiu<T>, rangeeu<T>,
							rangeui<T>, rangeii<T>, rangeei<T>,
							rangeue<T>, rangeie<T>, rangeee<T>
						>&
					)
					(*this)
				);
		}
	};
}

#endif
