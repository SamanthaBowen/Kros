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

#ifndef Kros_Aux_Input_Path_hpp
#define Kros_Aux_Input_Path_hpp

#include <algorithm>
#include <vector>
#include <Kros/Utils/Hash/hash.hpp>

#include "Component.hpp"

namespace Kros::Aux::Input
{
	/*!
		\brief A chain of Components used to access values within a Controller.

		This is analogous to OpenXR's XrPath.

		\tparam T The value type (or void if unknown).
	*/
	template <typename T = void>
	class Path;

	namespace detail
	{
		template <typename T>
		class PathIterator
		{
			friend class Input::Path<T>;

			public:
				using difference_type = size_t;
				using value_type = Component<void>;
				using pointer = const value_type*;
				using reference = const value_type&;
				using iterator_category = std::input_iterator_tag;

				bool operator==(const PathIterator<T> &rhs) const;
				bool operator!=(const PathIterator<T> &rhs) const;
				reference operator*() const;
				pointer operator->() const;
				PathIterator<T>& operator++();
				PathIterator<T> operator++(int);

				PathIterator<T> operator +(size_t offset);
				PathIterator<T> &operator +=(size_t offset);
			private:
				PathIterator(const Path<T> *path, size_t index);

				const Path<T> *mPath;
				size_t mIndex;
		};
	}

	template <typename L>
	Path<void> operator /(const Path<L> &lhs, const Path<void> &rhs);

	template <typename L, typename R>
	Path<R> operator /(const Path<L> &lhs, const Path<R> &rhs);

	// TODO: Inherit from Path<void>?
	template <typename T>
	class Path
	{
		template <typename L>
		friend Path<void> Input::operator /(const Path<L> &lhs, const Path<void> &rhs);

		template <typename L, typename R>
		friend Path<R> Input::operator /(const Path<L> &lhs, const Path<R> &rhs);

		friend class detail::PathIterator<T>;

		public:
			using iterator = detail::PathIterator<T>;

			Path(const Path<T> &other) = default;
			Path(Path<T> &&other) = default;

			explicit Path(const Path<void> &other);

			template <typename U>
			explicit Path(const Path<U> &other);

			template <typename U>
			explicit Path(Path<U> &&other);

			Path(Component<T> other);

			template <typename U>
			bool operator==(const Path<U> &rhs) const;

			size_t hash_code() const;

			//! \brief Get the begin iterator of Components.
			iterator begin() const;

			//! \brief Get the end (after-the-last) iterator of Components.
			iterator end() const;

			bool empty() const;
			size_t length() const;

			/*!
				\brief Get the parent Path of this Path.

				\returns This without the last component, or an empty Path if this is already empty.
			*/
			Path<void> parent_path() const;
		private:
			std::vector<Component<void>> mSegmentsFirst;
			Component<T> mSegmentLast;

			Path();

			size_t size() const;
	};

	/*!
		\brief Void specialization of Path where void represents an unknown type.

		Since the value type is treated as unknown, this can be implicitly cast from a Path of any value type.
	*/
	template <>
	class Path<void>
	{
		template <typename L>
		friend Path<void> Input::operator /(const Path<L> &lhs, const Path<void> &rhs);

		template <typename L, typename R>
		friend Path<R> Input::operator /(const Path<L> &lhs, const Path<R> &rhs);

		public:
			using iterator = std::vector<Component<void>>::const_iterator;

			//! \brief Construct an empty path.
			Path() = default;

			template <typename U>
			Path(const Path<U> &other);

			//! \brief Construct with a single Component.
			Path(Component<void> other);

			//! \brief Construct by appending.
			Path(const Path<void> &lhs, const Path<void> &rhs);
			// TODO: Move Reference Versions

			Path(const iterator &begin, const iterator &end);

			template <typename T>
			Path(const typename Path<T>::iterator &begin, const typename Path<T>::iterator &end);

			template <typename U>
			bool operator==(const Path<U> &rhs) const;

			size_t hash_code() const;

			//! \brief Get the begin iterator of Components.
			iterator begin() const;

			//! \brief Get the end (after-the-last) iterator of Components.
			iterator end() const;

			bool empty() const;
			size_t length() const;

			/*!
				\brief Get the parent Path of this Path.

				\returns This without the last component, or an empty Path if this is already empty.
			*/
			Path<void> parent_path() const;
		private:
			std::vector<Component<void>> mSegments;

			size_t size() const;
	};

	template <typename T>
	using VariablePath = Path<std::shared_ptr<Variable<T>>>;

	template <typename T>
	using InSignalPath = Path<std::shared_ptr<InSignal<T>>>;

	template <typename T>
	inline std::string to_string(const Path<T> &obj)
	{
		if (obj.empty())
			return "(empty)";

		std::string result;
		bool first = true;

		for (const auto component : obj)
		{
			if (first)
				first = false;
			else
				result += "/";

			result += component.GetId().ReverseDomainName;
		}

		return result;
	}

	/*!
		\brief Append two paths.

		\param lhs The path to be appeneded before.
		\param rhs The Component as a path to append after.
	*/
	template <typename L, typename R>
	inline Path<R> operator /(const Path<L> &lhs, const Component<R> &rhs)
	{
		return lhs / Path<R>(rhs);
	}

	/*!
		\brief Append two paths.

		\param lhs The Component as a path to be appeneded before.
		\param rhs The path to append after.
	*/
	template <typename L, typename R>
	inline Path<R> operator /(const Component<L> &lhs, const Path<R> &rhs)
	{
		return Path<L>(lhs) / rhs;
	}

	/*!
		\brief Append two paths.

		\param lhs The Component as a path to be appeneded before.
		\param rhs The Component as a path to append after.
	*/
	template <typename L, typename R>
	inline Path<R> operator /(const Component<L> &lhs, const Component<R> &rhs)
	{
		return Path<L>(lhs) / Path<R>(rhs);
	}

	/*!
		\brief Append two paths.

		\param lhs The path to be appeneded before.
		\param rhs The path to append after.
	*/
	template <typename L>
	inline Path<void> operator /(const Path<L> &lhs, const Path<void> &rhs)
	{
		Path<void> path;

		path.mSegments.reserve(lhs.size() + rhs.size());
		path.mSegments.insert(path.mSegments.end(), lhs.begin(), lhs.end());
		path.mSegments.insert(path.mSegments.end(), rhs.begin(), rhs.end());

		return path;
	}

	/*!
		\brief Append two paths.

		\param lhs The path to be appeneded before.
		\param rhs The path to append after.
	*/
	template <typename L, typename R>
	inline Path<R> operator /(const Path<L> &lhs, const Path<R> &rhs)
	{
		Path<R> path;

		path.mSegmentsFirst.reserve(lhs.size() + rhs.mSegmentsFirst.size());
		path.mSegmentsFirst.insert(path.mSegmentsFirst.end(), lhs.begin(), lhs.end());
		path.mSegmentsFirst.insert(path.mSegmentsFirst.end(), rhs.mSegmentsFirst.begin(), rhs.mSegmentsFirst.end());
		path.mSegmentLast = rhs.mSegmentLast;

		return path;
	}

	inline Path<void>::Path(Component<void> other) :
		mSegments({ other })
	{
	}

	inline Path<void>::Path(const Path<void>::iterator &begin, const Path<void>::iterator &end) :
		mSegments(begin, end)
	{
	}

	template <typename T>
	inline Path<void>::Path(const typename Path<T>::iterator &begin, const typename Path<T>::iterator &end) :
		mSegments(begin, end)
	{
	}

	template <typename T>
	inline Path<T>::Path(Component<T> other) :
		mSegmentLast(other)
	{
	}

	template <typename U>
	inline Path<void>::Path(const Path<U> &other)
	{
		mSegments.insert(mSegments.begin(), other.begin(), other.end());
	}

	template <typename T>
	inline Path<T>::Path(const Path<void> &other)
	{
		const auto otherBegin = other.begin();
		const auto otherEnd = other.end();

		if (otherBegin < otherEnd)
		{
			mSegmentsFirst = std::vector<Component<void>>(otherBegin, otherEnd - 1);
			mSegmentLast = *(otherEnd - 1);
		}
		else
			throw std::invalid_argument("Empty path can't be cast to a path to a specific type.");
	}

	template <typename T>
	template <typename U>
	inline Path<T>::Path(const Path<U> &other) :
		mSegmentsFirst(other.mSegmentsFirst),
		mSegmentLast(other.mSegmentLast)
	{
	}

	template <typename T>
	template <typename U>
	inline Path<T>::Path(Path<U> &&other) :
		mSegmentsFirst(std::move(other.mSegmentsFirst)),
		mSegmentLast(std::move(other.mSegmentLast))
	{
	}

	template <typename T>
	inline Path<T>::Path() :
		mSegmentLast(nullptr)
	{
	}

	template <typename U>
	inline bool Path<void>::operator==(const Path<U> &rhs) const
	{
		return std::equal(begin(), end(), rhs.begin(), rhs.end());
	}

	template <typename T>
	template <typename U>
	inline bool Path<T>::operator==(const Path<U> &rhs) const
	{
		return std::equal(begin(), end(), rhs.begin(), rhs.end());
	}

	inline size_t Path<void>::hash_code() const
	{
		return Utils::collection_hash(mSegments);
	}

	template <typename T>
	inline size_t Path<T>::hash_code() const
	{
		return Utils::combined_hash(mSegmentsFirst, mSegmentLast);
	}

	inline Path<void>::iterator Path<void>::begin() const
	{
		return mSegments.begin();
	}

	inline Path<void>::iterator Path<void>::end() const
	{
		return mSegments.end();
	}

	template <typename T>
	inline typename Path<T>::iterator Path<T>::begin() const
	{
		return iterator(this, 0);
	}

	template <typename T>
	inline typename Path<T>::iterator Path<T>::end() const
	{
		return iterator(this, mSegmentsFirst.size() + 1);
	}

	inline size_t Path<void>::size() const
	{
		return mSegments.size();
	}

	template <typename T>
	inline size_t Path<T>::size() const
	{
		return mSegmentsFirst.size() + 1;
	}

	inline size_t Path<void>::length() const
	{
		return size();
	}

	template <typename T>
	inline size_t Path<T>::length() const
	{
		return size();
	}

	inline bool Path<void>::empty() const
	{
		return mSegments.empty();
	}

	template <typename T>
	inline bool Path<T>::empty() const
	{
		return false;
	}

	inline Path<void> Path<void>::parent_path() const
	{
		if (empty())
			return *this;
		else
		{
			Path<void> parentPath;

			parentPath.mSegments.insert(parentPath.mSegments.begin(), mSegments.begin(), mSegments.end() - 1);
			return parentPath;
		}
	}

	template <typename T>
	inline Path<void> Path<T>::parent_path() const
	{
		Path<void> parentPath;

		parentPath.mSegments = mSegmentsFirst;
		return parentPath;
	}

	template <typename T>
	inline detail::PathIterator<T>::PathIterator(const Path<T> *path, size_t index) :
		mPath(path),
		mIndex(index)
	{
	}

	template <typename T>
	inline bool detail::PathIterator<T>::operator!=(const detail::PathIterator<T> &rhs) const
	{
		return (mPath != rhs.mPath) or (mIndex != rhs.mIndex);
	}

	template <typename T>
	inline typename detail::PathIterator<T>::reference detail::PathIterator<T>::operator*() const
	{
		if (mIndex < mPath->mSegmentsFirst.size())
			return mPath->mSegmentsFirst[mIndex];
		else if (mIndex == mPath->mSegmentsFirst.size())
			return mPath->mSegmentLast;
		else
			throw std::out_of_range("Index larger than Path segment count.");
	}

	template <typename T>
	inline typename detail::PathIterator<T>::pointer detail::PathIterator<T>::operator->() const
	{
		return &(operator *());
	}

	template <typename T>
	inline detail::PathIterator<T>& detail::PathIterator<T>::operator++()
	{
		++mIndex;
		return *this;
	}

	template <typename T>
	inline detail::PathIterator<T> detail::PathIterator<T>::operator++(int)
	{
		detail::PathIterator<T> before = *this;
		++(*this);

		return before;
	}

	template <typename T>
	inline detail::PathIterator<T> detail::PathIterator<T>::operator +(size_t offset)
	{
		return detail::PathIterator<T>(mPath, mIndex + offset);
	}

	template <typename T>
	inline detail::PathIterator<T> &detail::PathIterator<T>::operator +=(size_t offset)
	{
		mIndex += offset;
		return *this;
	}
}

namespace std
{
	template <typename T>
	struct hash<Kros::Aux::Input::Path<T>>
	{
		size_t operator()(const Kros::Aux::Input::Path<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
