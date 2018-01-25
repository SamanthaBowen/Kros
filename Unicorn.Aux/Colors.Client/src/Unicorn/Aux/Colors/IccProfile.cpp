#include "IccProfile.hpp"

#include <lcms2.h>

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Colors;

IccProfile IccProfile::sProfileXYZ(cmsCreateXYZProfile());

IccProfile::IccProfile(const utf8 &filepath)
{
	mLcmsHandle = cmsOpenProfileFromFile(filepath.c_str(), "r");
}

IccProfile::IccProfile(void *lcmsHandle) :
	mLcmsHandle(lcmsHandle)
{
}

IccProfile::~IccProfile()
{
	cmsCloseProfile(mLcmsHandle);
}
