#include "VisualGlxInfo.hpp"

#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::LowProtocol;

// TODO: Move to BlobIo
namespace
{
	template <typename T>
	void Read32(BlobReader &reader, T &in)
	{
		if constexpr(sizeof(T) == sizeof(uint32_t))
		{
			if constexpr (is_enum_v<T>)
				reader.Read((uint32_t&)(in));
			else
				reader.Read(in);
		}
		else
		{
			uint32_t val;
			reader.Read(val);
			in = T(val);
		}
	}

	template <typename T>
	void Write32(BlobWriter &writer, T out)
	{
		if constexpr(sizeof(T) == sizeof(uint32_t))
		{
			if constexpr (is_enum_v<T>)
				writer.Write(uint32_t(out));
			else
				writer.Write(out);
		}
		else
			writer.Write(uint32_t(out));
	}
}

void VisualGlxInfo::Read(LowProtocol::BlobReader &reader, uint32_t attributeCount, VisualGlxInfo &in)
{
	in = VisualGlxInfo();

	if (attributeCount < 17)
		throw logic_error("attributeCount less than standard.");

	Read32(reader, in.Class);
	Read32(reader, in.IsRgba);
	Read32(reader, in.RedBitCount);
	Read32(reader, in.GreenBitCount);
	Read32(reader, in.BlueBitCount);
	Read32(reader, in.AlphaBitCount);
	Read32(reader, in.AccumulatorRedBitCount);
	Read32(reader, in.AccumulatorGreenBitCount);
	Read32(reader, in.AccumulatorBlueBitCount);
	Read32(reader, in.AccumulatorAlphaBitCount);
	Read32(reader, in.HasDoubleBuffer);
	Read32(reader, in.HasStereo);
	Read32(reader, in.ColorBitCount);
	Read32(reader, in.DepthBitCount);
	Read32(reader, in.StencilBitCount);
	Read32(reader, in.AuxiliaryBufferCount);
	Read32(reader, in.Level);
	attributeCount -= 17;

	in.UnknownAttributes.resize(attributeCount);
	reader.Read(in.UnknownAttributes.data(), in.UnknownAttributes.size());
}

void VisualGlxInfo::Write(LowProtocol::BlobWriter &writer, uint32_t attributeCount) const
{
	if (attributeCount < 17)
		throw logic_error("attributeCount less than standard.");

	Write32(writer, Class);
	Write32(writer, IsRgba);
	Write32(writer, RedBitCount);
	Write32(writer, GreenBitCount);
	Write32(writer, BlueBitCount);
	Write32(writer, AlphaBitCount);
	Write32(writer, AccumulatorRedBitCount);
	Write32(writer, AccumulatorGreenBitCount);
	Write32(writer, AccumulatorBlueBitCount);
	Write32(writer, AccumulatorAlphaBitCount);
	Write32(writer, HasDoubleBuffer);
	Write32(writer, HasStereo);
	Write32(writer, ColorBitCount);
	Write32(writer, DepthBitCount);
	Write32(writer, StencilBitCount);
	Write32(writer, AuxiliaryBufferCount);
	Write32(writer, Level);
	attributeCount -= 17;

	if (UnknownAttributes.size() < attributeCount)
		throw logic_error("attributeCount too much.");

	writer.Write(UnknownAttributes.data(), attributeCount);
}
