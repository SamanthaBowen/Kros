#ifndef Unicorn_Utils_equatable_hpp
#define Unicorn_Utils_equatable_hpp

namespace Unicorn
{
namespace Utils
{
	template <typename T>
	class equatable
	{
		public:
			bool operator ==(const T & other)
			{
				return equals(other);
			}

			bool operator !=(const T &other)
			{
				return !(*this == other);
			}

			virtual bool equals(const T &other) const = 0;
			virtual std::size_t hash_code() const = 0;
		protected:
			virtual ~equatable() = default;
	};
}
}

namespace std
{
	template<typename T>
	struct hash<Unicorn::Utils::equatable<T>>
	{
		std::size_t operator()(const Unicorn::Utils::equatable<T> &obj) const
		{
			return std::hash<T>()(obj);
		}
	};
}

#endif
