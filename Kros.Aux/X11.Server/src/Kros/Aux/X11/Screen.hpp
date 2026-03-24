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

#ifndef Kros_Aux_X11_Screen_hpp
#define Kros_Aux_X11_Screen_hpp

#include <memory>
#include <unordered_map>
#include <unordered_set>

#include <boost/qvm/vec.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/make_scaled_unit.hpp>
#include <boost/units/systems/si.hpp>

#include "BackingStoreCondition.hpp"
#include "EventMask.hpp"
#include "Size.hpp"
#include "detail/Pixel.hpp"
#include "Visuals/Visual.hpp"
#include "GlxFramebufferConfigs/GlxFramebufferConfig.hpp"

namespace Kros::Aux::X11
{
	class Colormap;
	class InputOutputWindow;

	class Server;

	namespace detail
	{
		class VisualGroup;
	}

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	struct BackingStoreSupport
	{
		BackingStoreCondition Condition;
		bool SaveUnderAvailible;
	};

	class Screen
	{
		friend class X11::Server;

		public:
			Screen(Server *server, uint32_t id);

			void Write(LowProtocol::BlobWriter &writer) const;

			uint32_t GetId() const;

			GlxFramebufferConfig *AddGlxFramebufferConfig(const GlxFramebufferConfigInfo &info);
		private:
			using millimeter =
				boost::units::make_scaled_unit
				<
					boost::units::si::length /* meter */,
					boost::units::scale<10, boost::units::static_rational<-3>>
				>::type;

			using Length = boost::units::quantity<millimeter, uint16_t>;

			Server *mServer;
			uint32_t mId;

			InputOutputWindow *mRootWindow;
			Colormap *mDefaultColormap;
			detail::Pixel mWhitePixel;
			detail::Pixel mBlackPixel;
			EventMask mCurrentInputMasks;
			Size mSizeInPixels;
			boost::qvm::vec<Length, 2> mSizePhysical;
			uint16_t mMaxInstalledColormapsGuaranteed;
			uint16_t mMaxInstalledColormapsAbsolute;
			BackingStoreSupport mBackingStoreSupport;
			std::unordered_map<uint8_t, std::unique_ptr<detail::VisualGroup>> mVisualGroupsByDepth;

			std::unordered_set<GlxFramebufferConfig*> mGlxFbConfigs;
	};

	inline uint32_t Screen::GetId() const
	{
		return mId;
	}
}

#include "Resources/Colormap.hpp"
#include "Resources/InputOutputWindow.hpp"

#endif
