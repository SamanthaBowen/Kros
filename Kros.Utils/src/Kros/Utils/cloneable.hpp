#ifndef Unicorn_Utils_cloneable_hpp
#define Unicorn_Utils_cloneable_hpp

#include <memory>

namespace Unicorn::Utils
{
	// TODO: Free function `T *clone(T ?)`.

	/*!
		\ingroup Unicorn_Cpp_Utils
		\brief A base class for cloneable polymorphic types.

		\tparam T The derived type.
	*/
	template <typename T>
	class cloneable
	{
		public:
			virtual ~cloneable() {};

			/*!
				\brief Create a deep copy, or a copy that behaves as if it were a deep copy.

				\return The copy.
			*/
			virtual T *clone() const& = 0;

			/*!
				\brief Create a copy, potentially making this object invalid in the process.

				This is the move variant of clone.

				\return The copy.
			*/
			virtual T *clone() &&
			{
				static_assert(!std::is_rvalue_reference_v<decltype(*this)>);

				return clone();
			}

			/*!
				\brief Create a deep copy, or a copy that behaves as if it were a deep copy.

				\return A shared pointer to the copy.
			*/
			virtual std::shared_ptr<T> clone_shared() const&
			{
				return std::shared_ptr<T>(clone());
			}

			/*!
				\brief Create a copy, potentially making this object invalid in the process.

				This is the move variant of clone_shared.

				\return A shared pointer to the copy.
			*/
			virtual std::shared_ptr<T> clone_shared() &&
			{
				return std::shared_ptr<T>(std::move(*this).clone());
			}

			/*!
				\brief Create a deep copy, or a copy that behaves as if it were a deep copy.

				\return A unique pointer to the copy.
			*/
			std::unique_ptr<T> clone_unique() const&
			{
				return std::unique_ptr<T>(clone());
			}

			/*!
				\brief Create a copy, potentially making this object invalid in the process.

				This is the move variant of clone_unique.

				\return A unique pointer to the copy.
			*/
			std::unique_ptr<T> clone_unique() &&
			{
				return std::unique_ptr<T>(std::move(*this).clone());
			}
	};
}

#endif
