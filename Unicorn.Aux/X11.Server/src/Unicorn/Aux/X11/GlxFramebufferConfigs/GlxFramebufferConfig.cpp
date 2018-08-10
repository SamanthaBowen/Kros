#include "GlxFramebufferConfig.hpp"

#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::LowProtocol;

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
