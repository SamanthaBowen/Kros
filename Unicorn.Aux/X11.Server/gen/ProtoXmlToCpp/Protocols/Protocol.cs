using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public class Protocol
	{
		public static readonly XName XmlName = XName.Get("xcb");
		private static readonly XName sHeaderXmlName = XName.Get("header");

		private Dictionary<string, Type> mTypes = new Dictionary<string, Type>();
		private SortedSet<RequestType> mRequestTypes = new SortedSet<RequestType>(new RequestType.MajorOpcodeComparer());
		private SortedSet<ErrorType> mErrorTypes = new SortedSet<ErrorType>(new ErrorType.ErrorCodeComparer());
		private SortedSet<EventType> mEventTypes = new SortedSet<EventType>(new EventType.ResponseTypeComparer());

		private string mHeader;

		public IEnumerable<RequestType> RequestTypes
		{
			get
			{
				return mRequestTypes;
			}
		}

		public IEnumerable<ErrorType> ErrorTypes
		{
			get
			{
				return mErrorTypes;
			}
		}

		public IEnumerable<EventType> EventTypes
		{
			get
			{
				return mEventTypes;
			}
		}

		public Protocol(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sHeaderXmlName)
					mHeader = attribute.Value;
				else
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (elementName == RequestType.XmlName)
					mRequestTypes.Add(new RequestType(element));
				else if (ErrorType.GetIsXmlName(elementName))
					mErrorTypes.Add(ErrorType.FromXml(element));
				else if (EventType.GetIsXmlName(elementName))
					mEventTypes.Add(EventType.FromXml(element));
				else if (Type.GetIsXmlName(elementName))
				{
					Type type = Type.FromXml(element);
					mTypes.Add(type.Name, type);
				}
				else
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Protocol Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Protocol Element Name: " + unknownElementName.ToString());
		}
	}
}
