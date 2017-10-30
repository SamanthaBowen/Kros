#ifndef Unicorn_Core_detail_Indexing_hpp
#define Unicorn_Core_detail_Indexing_hpp

#include <stdexcept>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

namespace Unicorn
{
namespace Core
{
namespace detail
{
	template <typename Value, typename Key>
	class Indexing
	{
		public:
			Indexing();

			const Value &operator[](Key index) const;
			bool Contains(const Value &value) const;
			Key GetIndexOf(const Value &value);
			Key Add(const Value &value);
			void Add(const Value &value, Key index);
			void Remove(const Value &value);
		private:
			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<Key>,
				boost::bimaps::unordered_set_of<Value>
			> mMap;

			Key mNextIndex;
	};

	template <typename Value, typename Key>
	Indexing<Value, Key>::Indexing() :
		mNextIndex(0)
	{
	}

	template <typename Value, typename Key>
	const Value &Indexing<Value, Key>::operator[](Key index) const
	{
		return mMap.left.at(index);
	}

	template <typename Value, typename Key>
	bool Indexing<Value, Key>::Contains(const Value &value) const
	{
		return mMap.right.count(value) > 0;
	}

	template <typename Value, typename Key>
	Key Indexing<Value, Key>::GetIndexOf(const Value &value)
	{
		return Add(value);
	}

	template <typename Value, typename Key>
	Key Indexing<Value, Key>::Add(const Value &value)
	{
		if (mMap.right.count(value) > 0)
			return mMap.right.at(value);

		const auto firstNextIndex = mNextIndex;

		while (true)
		{
			if (mMap.left.count(mNextIndex) <= 0)
			{
				auto index = mNextIndex++;

				mMap.right.insert({value, index});
				return index;
			}
			else
			{
				++mNextIndex;

				if (mNextIndex == firstNextIndex)
					throw std::logic_error("Out of indexes."); // TODO: Throw more specific exception.
			}
		}
	}

	template <typename Value, typename Key>
	void Indexing<Value, Key>::Add(const Value &value, Key index)
	{
		if (mMap.right.count(value) > 0)
			throw std::logic_error("Index already assigned."); // TODO: Throw more specific exception.

		mMap.right.insert({value, index});
	}

	template <typename Value, typename Key>
	void Indexing<Value, Key>::Remove(const Value &value)
	{
		mMap.right.erase(value);
	}
}
}
}

#endif
