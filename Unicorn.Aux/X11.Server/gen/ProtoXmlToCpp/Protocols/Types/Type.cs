using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public abstract class Type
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
			else if (xmlName == Union.XmlName)
				return true;

			return false;
		}

		public static Type FromXml(XElement xml)
		{
			var xmlName = xml.Name;

			if (ErrorType.GetIsXmlName(xmlName))
				return ErrorType.FromXml(xml);
			else if (EventType.GetIsXmlName(xmlName))
				return EventType.FromXml(xml);
			else if (xmlName == Enum.XmlName)
				return new Enum(xml);
			else if (xmlName == RequestType.XmlName)
				return new RequestType(xml);
			else if (xmlName == Struct.XmlName)
				return new Struct(xml);
			else if (xmlName == Union.XmlName)
				return new Union(xml);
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
	}
}
