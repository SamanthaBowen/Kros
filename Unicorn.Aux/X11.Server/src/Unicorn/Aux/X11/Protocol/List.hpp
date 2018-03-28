#ifndef Unicorn_Aux_X11_Protocol_List_hpp
#define Unicorn_Aux_X11_Protocol_List_hpp

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	template <typename Container, typename LengthT>
	class List
	{
		public:
			using value_type = typename Container::value_type;

			List(const List &obj) = default;
			List(List &&obj) = default;
			List(Container &container);

			operator List<const Container, LengthT>();
			operator Container &();

			const value_type &operator[](LengthT index) const;
			value_type &operator[](LengthT index);

			LengthT size() const;
			void resize(LengthT newSize);
		private:
			Container &mContainer;
	};

	template <typename Container, typename LengthT>
	List<Container, LengthT>::List(Container &container) :
		mContainer(container)
	{
	}

	template <typename Container, typename LengthT>
	List<Container, LengthT>::operator List<const Container, LengthT>()
	{
		return List<const Container, LengthT>(mContainer);
	}

	template <typename Container, typename LengthT>
	List<Container, LengthT>::operator Container &()
	{
		return mContainer;
	}

	template <typename Container, typename LengthT>
	const typename List<Container, LengthT>::value_type &List<Container, LengthT>::operator[](LengthT index) const
	{
		return mContainer[index];
	}

	template <typename Container, typename LengthT>
	typename List<Container, LengthT>::value_type &List<Container, LengthT>::operator[](LengthT index)
	{
		return mContainer[index];
	}

	template <typename Container, typename LengthT>
	LengthT List<Container, LengthT>::size() const
	{
		return mContainer.size();
	}

	template <typename Container, typename LengthT>
	void List<Container, LengthT>::resize(LengthT newSize)
	{
		return mContainer.resize(newSize);
	}
}
}
}
}

#endif
