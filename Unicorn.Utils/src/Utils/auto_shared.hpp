#ifndef Unicorn_Utils_auto_shared_hpp
#define Unicorn_Utils_auto_shared_hpp

#include <memory>

namespace Unicorn
{
namespace Utils
{
	template <typename T>
	class auto_shared
	{
		public:
			std::shared_ptr<T> yield_shared_from_this()
			{
				return std::exchange(mSharedSelf, nullptr);
			}

			std::shared_ptr<const T> shared_from_this() const
			{
				return mWeakSelf.lock();
			}

			std::shared_ptr<T> shared_from_this()
			{
				return mWeakSelf.lock();
			}

			std::weak_ptr<const T> weak_from_this() const
			{
				return mWeakSelf;
			}

			std::weak_ptr<T> weak_from_this()
			{
				return mWeakSelf;
			}
		protected:
			auto_shared() :
				mSharedSelf((T*)this),
				mWeakSelf(mSharedSelf)
			{
			}

			~auto_shared()
			{
				if (mWeakSelf.use_count() > 0)
				{
					// TODO: Throw exception.
				}
			}
		private:
			std::shared_ptr<T> mSharedSelf;
			std::weak_ptr<T> mWeakSelf;

	};

	template <typename T>
	std::shared_ptr<T> yield_shared(T &obj)
	{
		return (std::shared_ptr<T>)(obj.yield_shared_from_this());
	}

	template <typename T>
	std::shared_ptr<T> yield_shared(T *obj)
	{
		return std::static_pointer_cast<T>(obj->yield_shared_from_this());
	}
}
}

#endif
