#ifndef Unicorn_Utils_cloneable_hpp
#define Unicorn_Utils_cloneable_hpp

#include <memory>

namespace Unicorn
{
namespace Utils
{
	template <typename T>
	class cloneable
	{
		public:
			virtual ~cloneable() {};

			virtual T *clone() const = 0;
			virtual T *move_clone() = 0;

			virtual std::shared_ptr<T> clone_shared() const
			{
				return std::shared_ptr<T>(clone());
			}

			virtual std::shared_ptr<T> move_clone_shared()
			{
				return std::shared_ptr<T>(move_clone());
			}

			std::unique_ptr<T> clone_unique() const
			{
				return std::unique_ptr<T>(clone());
			}

			std::unique_ptr<T> move_clone_unique()
			{
				return std::unique_ptr<T>(move_clone());
			}
	};
}
}

#endif
