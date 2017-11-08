#ifndef Unicorn_Utils_array_view_hpp
#define Unicorn_Utils_array_view_hpp

namespace Unicorn
{
namespace Utils
{
	template <typename T>
	class array_view
	{
		public:
			constexpr array_view(const T *data, size_t size);
			constexpr array_view(const T (&data)[], size_t size);

			template <size_t L>
			constexpr array_view(const T (&data)[L]);

			// TODO: Finish

			constexpr const T &operator[](size_t index) const;
			constexpr const T &front() const;
			constexpr const T &back() const;
			constexpr const T *data() const;

			constexpr const T *begin() const;
			constexpr const T *end() const;
			constexpr const T *cbegin() const;
			constexpr const T *cend() const;
			constexpr size_t size() const;
		private:
			const T *mData;
			const size_t mSize;
	};

	template <typename T>
	constexpr array_view<T>::array_view(const T *data, size_t size) :
		mData(data),
		mSize(size)
	{
	}

	template <typename T>
	constexpr array_view<T>::array_view(const T (&data)[], size_t size) :
		mData(&data[0]),
		mSize(size)
	{
	}

	template <typename T>
	template <size_t L>
	constexpr array_view<T>::array_view(const T (&data)[L]) :
		mData(&data[0]),
		mSize(L)
	{
	}

	template <typename T>
	constexpr const T &array_view<T>::operator[](size_t index) const
	{
		return mData[index];
	}

	template <typename T>
	constexpr const T &array_view<T>::front() const
	{
		return mData[0];
	}

	template <typename T>
	constexpr const T &array_view<T>::back() const
	{
		return mData[mSize - 1];
	}

	template <typename T>
	constexpr const T *array_view<T>::data() const
	{
		return mData;
	}

	template <typename T>
	constexpr const T *array_view<T>::begin() const
	{
		return mData;
	}

	template <typename T>
	constexpr const T *array_view<T>::end() const
	{
		return mData + mSize;
	}

	template <typename T>
	constexpr const T *array_view<T>::cbegin() const
	{
		return begin();
	}

	template <typename T>
	constexpr const T *array_view<T>::cend() const
	{
		return end();
	}

	template <typename T>
	constexpr size_t array_view<T>::size() const
	{
		return mSize;
	}
}
}

#endif
