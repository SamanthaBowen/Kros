#include "Screen.hpp"

#include <boost/qvm/vec_access.hpp>

#include "Server.hpp"
#include "detail/VisualGroup.hpp"
#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace boost::units::si;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;
using namespace Unicorn::Aux::X11::LowProtocol;

Screen::Screen(Server *server, uint32_t id) :
	mServer(server),
	mId(id)
{
}

/*
	X11 Format:
		Window* RootWindow
		Colormap* DefaultColormap
		Pixel WhitePixel
		Pixel BlackPixel
		EventMask(uint32) CurrentInputMasks
		Size SizeInPixels
		uint16 WidthInMillimeters
		uint16 HeightInMillimeters
		uint16 MinInstalledColormaps
		uint16 MaxInstalledColormaps
		Visual* RootVisual
		BackingStoreCondition(uint8) BackingStore
		bool SaveUnders
		uint8 RootDepth
		uint8 AllowedDepths.length
		list(VisualGroup) AllowedDepths
*/
void Screen::Write(LowProtocol::BlobWriter &writer) const
{
	writer.Write(mRootWindow->GetId());
	writer.Write(mDefaultColormap->GetId());
	writer.Write(mWhitePixel);
	writer.Write(mBlackPixel);
	writer.Write(uint32_t(mCurrentInputMasks));
	writer.Write(mRootWindow->GetSize());
	writer.Write(X(mSizePhysical).value());
	writer.Write(Y(mSizePhysical).value());
	writer.Write(mMaxInstalledColormapsGuaranteed);
	writer.Write(mMaxInstalledColormapsAbsolute);
	writer.Write(mRootWindow->GetVisual()->GetId());
	writer.Write(uint8_t(mBackingStoreSupport.Condition));
	writer.Write(mBackingStoreSupport.SaveUnderAvailible);
	writer.Write(mRootWindow->GetDepth());
	writer.Write(uint8_t(mVisualGroupsByDepth.size()));

	for (auto &&visualGroupPair : mVisualGroupsByDepth)
		visualGroupPair.second->Write(writer);
}

GlxFramebufferConfig *Screen::AddGlxFramebufferConfig(const GlxFramebufferConfigInfo &info)
{
	auto glxFbConfig = mServer->mGlxFbConfigManager.CreateGlxFramebufferConfig(info);

	mGlxFbConfigs.insert(glxFbConfig);
	return glxFbConfig;
}
