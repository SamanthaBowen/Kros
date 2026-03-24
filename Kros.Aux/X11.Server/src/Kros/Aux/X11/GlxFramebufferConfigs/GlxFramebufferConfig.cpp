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

#include "GlxFramebufferConfig.hpp"

#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::LowProtocol;

void GlxFramebufferConfigInfo::Read
(
	Server &server, BlobReader &reader,
	uint32_t attributeCount,
	GlxFramebufferConfigInfo &in
)
{
	in = GlxFramebufferConfigInfo();

	for (uint32_t i = 0; i < attributeCount; ++i)
	{
		GlxFramebufferConfig::AttributeId attributeId;
		uint32_t attributeValue;

		reader.Read((uint32_t&)(attributeId));
		reader.Read(attributeValue);

		switch (attributeId)
		{
			case GlxFramebufferConfig::AttributeId::FramebufferConfigId:
				in.Id = attributeValue;
				break;
			default:
				in.ExtraUnknownAttributes.emplace_back(attributeId, attributeValue);
				break;
		}
	}
}

void GlxFramebufferConfigInfo::Write(LowProtocol::BlobWriter &writer, uint32_t attributeCount) const
{
	if (Id && (attributeCount >= 1))
	{
		writer.Write(uint32_t(GlxFramebufferConfig::AttributeId::FramebufferConfigId));
		writer.Write(*Id);
		--attributeCount;
	}

	if (ExtraUnknownAttributes.size() < attributeCount)
		throw logic_error("attributeCount too large.");

	for (uint32_t i = 0; i < attributeCount; ++i)
	{
		const auto &attr = ExtraUnknownAttributes.at(i);

		writer.Write(uint32_t(attr.first));
		writer.Write(attr.second);
	}
}

GlxFramebufferConfig::GlxFramebufferConfig(const GlxFramebufferConfigInfo &info) :
	IdentifiedObject(*info.Id)
{
	for (const auto &attribute : info.ExtraUnknownAttributes)
		mExtraUnknownAttributes.emplace(attribute.first, attribute.second);
}
