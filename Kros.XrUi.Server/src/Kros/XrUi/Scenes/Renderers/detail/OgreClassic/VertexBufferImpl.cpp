#include "VertexBufferImpl.hpp"

#include <boost/qvm/vec_operations.hpp>
#include <Kros/Utils/size_of.hpp>
#include <OgreHardwareBufferManager.h>

#include "Kros/XrUi/Scenes/Elements/AttributeReference.hpp"

#include "Interop.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

namespace
{
	static auto SpatialFloat2Format = ElementTraits<vec<float, 2>>::GetFormat();
	static auto SpatialFloat3Format = ElementTraits<vec<float, 3>>::GetFormat();
	static auto SpatialFloat4Format = ElementTraits<vec<float, 4>>::GetFormat();
	static auto SpatialDouble2Format = ElementTraits<vec<double, 2>>::GetFormat();
	static auto SpatialDouble3Format = ElementTraits<vec<double, 3>>::GetFormat();
	static auto SpatialDouble4Format = ElementTraits<vec<double, 4>>::GetFormat();

	Ogre::VertexElementSemantic ToOgreVertexElementSemantic(BuiltinAttribute attribute)
	{
		switch (attribute)
		{
			case Attribute::Position:
				return Ogre::VertexElementSemantic::VES_POSITION;
			// TODO: Blend Weights and Indexes
			case Attribute::Normal:
				return Ogre::VertexElementSemantic::VES_NORMAL;
			case Attribute::Diffuse:
				return Ogre::VertexElementSemantic::VES_DIFFUSE;
			case Attribute::SpecularColor:
				return Ogre::VertexElementSemantic::VES_SPECULAR;
			case Attribute::TexturePoint:
				return Ogre::VertexElementSemantic::VES_TEXTURE_COORDINATES;
			// TODO: Binormal and Tangent
			case Attribute::Null:
			case Attribute::Direction:
			case Attribute::X:
			case Attribute::Y:
			case Attribute::Z:
			case Attribute::W:
			case Attribute::Color:
			case Attribute::Red:
			case Attribute::Green:
			case Attribute::Blue:
			case Attribute::Alpha:
			case Attribute::Depth:
			case Attribute::Stencil:
			case Attribute::RangeAndAttenuation:
			case Attribute::Ambient:
			case Attribute::SpecularShininess:
			case Attribute::Emissive:
			case Attribute::TextureUnit:
			case Attribute::Transform:
			case Attribute::VertexIndex:
				throw logic_error("Vertex attribute either not supported or not allowed.");
		}

		throw invalid_argument("Invalid Enum Value");
	}

	void AddSpatialElement(OgreClassic::VertexBufferImpl& impl, Ogre::VertexElementSemantic semantic, size_t& currentOffset, const StructFormatField& field)
	{
		if (field.Format == SpatialFloat2Format)
			impl.Elements.emplace_back(currentOffset, Ogre::VertexElementType::VET_FLOAT2, semantic);
		else if (field.Format == SpatialFloat3Format)
			impl.Elements.emplace_back(currentOffset, Ogre::VertexElementType::VET_FLOAT3, semantic);
		else if (field.Format == SpatialFloat4Format)
			impl.Elements.emplace_back(currentOffset, Ogre::VertexElementType::VET_FLOAT4, semantic);
		else if (field.Format == SpatialDouble2Format)
			impl.Elements.emplace_back(currentOffset, Ogre::VertexElementType::VET_DOUBLE2, semantic);
		else if (field.Format == SpatialDouble3Format)
			impl.Elements.emplace_back(currentOffset, Ogre::VertexElementType::VET_DOUBLE3, semantic);
		else if (field.Format == SpatialDouble4Format)
			impl.Elements.emplace_back(currentOffset, Ogre::VertexElementType::VET_DOUBLE4, semantic);
		else
			throw logic_error("Spatial element format not supported.");

		currentOffset += field.Format.TryGetSizeInBytes().value();
	}
}

OgreClassic::VertexBufferImpl::VertexBufferImpl(StructBuffer vertexBuffer)
{
	auto vertexFormat = get<StructFormat>(vertexBuffer.GetElementFormat());

	size_t currentOffset = 0;
	bool hasPosition = false;

	for (const auto& field : vertexFormat.GetFields())
	{
		if (const auto attributeB = field.Attribute.TryGetBuiltin())
		{
			switch (*attributeB)
			{
				case Attribute::Null:
					throw std::logic_error("Null vertex attribute.");
					break;
				case Attribute::Position:
					hasPosition = true;
					AddSpatialElement(*this, ToOgreVertexElementSemantic(*attributeB), currentOffset, field);
					break;
				case Attribute::Normal:
				case Attribute::TexturePoint:
					AddSpatialElement(*this, ToOgreVertexElementSemantic(*attributeB), currentOffset, field);
					break;
				// TODO: Binormal and Tangent
				case Attribute::Diffuse:
				case Attribute::SpecularColor:
					// TODO: AddColorElement(*this, ToOgreVertexElementSemantic(attributeB), currentOffset, field);
					throw std::logic_error("Internal Kros Error: Not yet implemented.");
					break;
				case Attribute::Depth:
				case Attribute::Stencil:
				case Attribute::Ambient:
				case Attribute::SpecularShininess:
				case Attribute::Emissive:
					throw std::logic_error("Internal Kros Error: Not yet implemented.");
					break;
				case Attribute::X:
				case Attribute::Y:
				case Attribute::Z:
				case Attribute::W:
				case Attribute::Color:
				case Attribute::Red:
				case Attribute::Green:
				case Attribute::Blue:
				case Attribute::Alpha:
				case Attribute::VertexIndex:
					throw std::logic_error("Attribute not supported.");
					break;
				default:
					throw std::logic_error("Unimplemented, possibly invalid, enum value.");
					break;
			}
		}
		else
			throw logic_error("Custom attributes not yet supported.");
	}

	// Set Bounds
	if (hasPosition)
	{
		OgreClassic::Bounds bounds = OgreClassic::Bounds::Zero;

		AttributeReference positionAttribute = vertexBuffer.GetElementFormat().TryGetAttributeReference(Attribute::Position).value();
		const auto positionAttributeOffset = positionAttribute.GetOffset();

		if (positionAttribute.GetFormat() == ElementTraits<vec<float, 3>>::GetFormat())
		{
			for (size_t i = 0; i < vertexBuffer.GetElementCount(); ++i)
			{
				vec<double, 3> position =
					*(const vec<float, 3> *)(vertexBuffer.GetElementPointer(i) + positionAttributeOffset);
				
				bounds.Box.merge(ToOgre(position));
				bounds.Radius = max(bounds.Radius, mag(position));
			}
		}
		else if (positionAttribute.GetFormat() == ElementTraits<vec<double, 3>>::GetFormat())
		{
			for (size_t i = 0; i < vertexBuffer.GetElementCount(); ++i)
			{
				vec<double, 3> position =
					*(const vec<double, 3> *)(vertexBuffer.GetElementPointer(i) + positionAttributeOffset);
				
				bounds.Box.merge(ToOgre(position));
				bounds.Radius = max(bounds.Radius, mag(position));
			}
		}
		else
		{
			for (size_t i = 0; i < vertexBuffer.GetElementCount(); ++i)
			{
				vec<double, 3> position =
					positionAttribute.Get<vec<double, 3>>(vertexBuffer.GetElementPointer(i));

				bounds.Box.merge(ToOgre(position));
				bounds.Radius = max(bounds.Radius, mag(position));
			}
		}

		Bounds = bounds;
	}

	Buffer =
		Ogre::HardwareBufferManager::getSingleton().createVertexBuffer
		(
			currentOffset,
			vertexBuffer.GetElementCount(),
			Ogre::HardwareBufferUsage::HBU_GPU_ONLY
		);

	Buffer->writeData(0, vertexBuffer.GetSize(), vertexBuffer.GetData(), true);
}
