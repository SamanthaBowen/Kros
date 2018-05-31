using System;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public abstract class Expression
	{
		public static bool GetIsXmlName(XName xmlName)
		{
			if (xmlName == FieldRef.XmlName)
				return true;
			else if (xmlName == Literal.XmlName)
				return true;
			else if (xmlName == Operation.XmlName)
				return true;

			return false;
		}

		public static Expression FromXml(XElement xml)
		{
			var xmlName = xml.Name;

			if (xmlName == FieldRef.XmlName)
				return new FieldRef(xml);
			else if (xmlName == Literal.XmlName)
				return new Literal(xml);
			else if (xmlName == Operation.XmlName)
				return new Operation(xml);
			else
				throw new NotSupportedException("Not a supported Expression.");
		}

		public abstract bool TryEvaluate(out int value);
	}
}
