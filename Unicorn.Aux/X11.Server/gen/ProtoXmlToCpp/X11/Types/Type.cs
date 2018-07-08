using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public abstract class Type :
		IType
	{
		protected static readonly XName sNameXmlName = XName.Get("name");

		public static bool GetIsXmlName(XName xmlName)
		{
			if (ErrorType.GetIsXmlName(xmlName))
				return true;
			else if (EventType.GetIsXmlName(xmlName))
				return true;
			else if (xmlName == Enum.XmlName)
				return true;
			else if (xmlName == RequestType.XmlName)
				return true;
			else if (xmlName == Struct.XmlName)
				return true;
			else if (xmlName == TypeAlias.XmlName)
				return true;
			else if (xmlName == Union.XmlName)
				return true;
			else if (xmlName == XidOriginalType.XmlName)
				return true;
			else if (xmlName == XidUnion.XmlName)
				return true;

			return false;
		}

		public static Type FromXml(Protocol protocol, XElement xml)
		{
			var xmlName = xml.Name;

			if (ErrorType.GetIsXmlName(xmlName))
				return ErrorType.FromXml(protocol, xml);
			else if (EventType.GetIsXmlName(xmlName))
				return EventType.FromXml(protocol, xml);
			else if (xmlName == Enum.XmlName)
				return new Enum(xml);
			else if (xmlName == RequestType.XmlName)
				return new RequestType(protocol, xml);
			else if (xmlName == Struct.XmlName)
				return new Struct(protocol, xml);
			else if (xmlName == TypeAlias.XmlName)
				return new TypeAlias(protocol, xml);
			else if (xmlName == Union.XmlName)
				return new Union(protocol, xml);
			else if (xmlName == XidOriginalType.XmlName)
				return new XidOriginalType(xml);
			else if (xmlName == XidUnion.XmlName)
				return new XidUnion(protocol, xml);
			else
				throw new NotSupportedException("Not a supported Type.");
		}

		protected static bool SupportsAttribute(XName attributeName)
		{
			if (attributeName == sNameXmlName)
				return true;

			return false;
		}

		protected static bool SupportsElement(XName elementName)
		{
			if (elementName == Doc.XmlName)
				return true;

			return false;
		}

		public string Name { get; private set; }

		private Doc mDoc;

		protected Type(XElement xml)
		{
			Name = xml.Attribute(sNameXmlName)?.Value;

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (elementName == Doc.XmlName)
					mDoc = new Doc(element);
			}
		}

		protected Type(string name, XElement xml)
		{
			Name = name;

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (elementName == Doc.XmlName)
					mDoc = new Doc(element);
			}
		}

		protected Type(string name)
		{
			Name = name;
		}

		public override string ToString()
		{
			return Name + " (" + GetType().Name + ")";
		}
	}
}
