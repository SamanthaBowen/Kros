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

#ifndef Kros_Aux_X11_GlxFramebufferConfigs_GlxFramebufferConfig_hpp
#define Kros_Aux_X11_GlxFramebufferConfigs_GlxFramebufferConfig_hpp

#include <optional>
#include <unordered_map>
#include <vector>

#include "../IdentifiedObject.hpp"

namespace Kros::Aux::X11
{
	class Server;

	namespace detail
	{
		class GlxFramebufferConfigManager;
	}

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	struct GlxFramebufferConfigInfo;

	class GlxFramebufferConfig :
		public IdentifiedObject
	{
		friend detail::GlxFramebufferConfigManager;

		public:
			// Copied from glx.h.
			enum class AttributeId :
				uint32_t
			{
				FramebufferConfigId	= 0x8013,
			};
		private:
			// TODO: A lot of stuff from VisualGlxInfo
			std::unordered_map<AttributeId, uint32_t> mExtraUnknownAttributes;

			GlxFramebufferConfig(const GlxFramebufferConfigInfo &info);
	};

	struct GlxFramebufferConfigInfo
	{
		// TODO: Change to TryRead
		static void Read
		(
			Server &server, LowProtocol::BlobReader &reader,
			uint32_t attributeCount,
			GlxFramebufferConfigInfo &in
		);

		std::optional<uint32_t> Id;
		std::vector<std::pair<GlxFramebufferConfig::AttributeId, uint32_t>> ExtraUnknownAttributes;

		void Write(LowProtocol::BlobWriter &writer, uint32_t attributeCount) const;
	};
}

#endif
