using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class RequestType :
		Structoid
	{
		public class MajorOpcodeComparer :
			IComparer<RequestType>
		{
			public int Compare(RequestType x, RequestType y)
			{
				return x.MajorOpcode.CompareTo(y.MajorOpcode);
			}
		}

		public static readonly XName XmlName = XName.Get("request");
		private static readonly XName sMajorOpcodeXmlName = XName.Get("opcode");
		private static readonly XName sCombineAdjacentXmlName = XName.Get("combine-adjacent");

		private List<ReplyType> mReplyTypes = new List<ReplyType>();

		public byte MajorOpcode { get; private set; }

		/// <summary>
		/// If this is true, requests of the same type can be safely combined.
		/// </summary>
		public bool CombineAdjacent { get; private set; }

		public IEnumerable<ReplyType> ReplyTypes
		{
			get
			{
				return mReplyTypes;
			}
		}

		public RequestType(Protocol protocol, XElement xml) :
			base(protocol, xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sMajorOpcodeXmlName)
					MajorOpcode = byte.Parse(attribute.Value);
				else if (attributeName == sCombineAdjacentXmlName)
					CombineAdjacent = bool.Parse(attribute.Value);
				else if (!Structoid.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (elementName == ReplyType.XmlName)
					mReplyTypes.Add(new ReplyType(protocol, element));
				else if (!Structoid.SupportsElement(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Request Type Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Request Type Element Name: " + unknownElementName.ToString());
		}
	}
}
