#ifndef Unicorn_Aux_Input_StateComponent_hpp
#define Unicorn_Aux_Input_StateComponent_hpp

#include "Component.hpp"

namespace Unicorn::Aux::Input
{
	template <typename T>
	class StateComponent :
		public Component<T>
	{
		public:
			StateComponent();
			virtual ~StateComponent() = default;

			T GetState() const;
		private:
			T mState;
			boost::signals2::scoped_connection mUpdatedConnection;
	};

	template <typename T>
	StateComponent<T>::StateComponent()
	{
		mUpdatedConnection =
			AddUpdatedHandler
			(
				[this](T value)
				{
					mState = value;
				}
			);
	}

	template <typename T>
	T StateComponent<T>::GetState() const
	{
		return mState;
	}
}

#endif
