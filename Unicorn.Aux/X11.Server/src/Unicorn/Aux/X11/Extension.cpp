#include "Extension.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

Extension::Extension(latin1 name) :
	mName(name),
	mIsRegistered(false),
	mMajorOpcode(MajorOpcode(0)),
	mEventCodesBase(ResponseType(0)),
	mErrorCodesBase(ErrorCode(0))
{
}

Extension::Extension
(
	latin1 name,
	MajorOpcode majorOpcode,
	ResponseType eventCodesBase,
	ErrorCode errorCodesBase
) :
	mName(move(name)),
	mIsRegistered(true),
	mMajorOpcode(majorOpcode),
	mEventCodesBase(eventCodesBase),
	mErrorCodesBase(errorCodesBase)
{
}

bool Extension::GetOwns(MajorOpcode majorOpcode) const
{
	if (mIsRegistered && (mMajorOpcode != MajorOpcode(0)))
		return mMajorOpcode == majorOpcode;
	else
		return false;
}

MajorOpcode Extension::GetMajorOpcode() const
{
	if (!mIsRegistered)
		throw logic_error("Not registered!");

	return mMajorOpcode;
}

void Extension::Register
(
	Protocol::MajorOpcode majorOpcode,
	Protocol::ResponseType eventCodesBase,
	ErrorCode errorCodesBase
)
{
	if (mIsRegistered)
		throw logic_error("Internal Unicorn Error: Extension already registered.");

	mIsRegistered = true;
	mMajorOpcode = majorOpcode;
	mEventCodesBase = eventCodesBase;
	mErrorCodesBase = errorCodesBase;
}
