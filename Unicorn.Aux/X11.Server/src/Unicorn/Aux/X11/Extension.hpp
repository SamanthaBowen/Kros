#ifndef Unicorn_Aux_X11_Extension_hpp
#define Unicorn_Aux_X11_Extension_hpp

#include "latin1.hpp"
#include "Protocol/MajorOpcode.hpp"
#include "Protocol/ResponseType.hpp"
#include "ErrorCode.hpp"

namespace Unicorn::Aux::X11
{
	namespace detail
	{
		class ExtensionManager;
	}

	class Extension
	{
		friend detail::ExtensionManager;

		public:
			const latin1 &GetName() const;
			bool GetIsRegistered() const;
			Protocol::MajorOpcode GetMajorOpcode() const;

			bool GetOwns(Protocol::MajorOpcode majorOpcode) const;

			void Register
			(
				Protocol::MajorOpcode majorOpcode,
				Protocol::ResponseType eventCodesBase,
				ErrorCode errorCodesBase
			);
		private:
			latin1 mName;
			bool mIsRegistered;
			Protocol::MajorOpcode mMajorOpcode;
			Protocol::ResponseType mEventCodesBase;
			ErrorCode mErrorCodesBase;

			Extension(latin1 name);

			Extension
			(
				latin1 name,
				Protocol::MajorOpcode majorOpcode,
				Protocol::ResponseType eventCodesBase,
				ErrorCode errorCodesBase
			);
	};

	inline const latin1 &Extension::GetName() const
	{
		return mName;
	}

	inline bool Extension::GetIsRegistered() const
	{
		return mIsRegistered;
	}
}

#endif
