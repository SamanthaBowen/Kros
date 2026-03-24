/*
	ProtoXmlToCpp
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

using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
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

		public IEnumerable<Type> Types
		{
			get
			{
				return mTypes.Values;
			}
		}

		public IEnumerable<Primitive> Primitives
		{
			get
			{
				return mTypes.Values.Where((x) => (x is Primitive)).Cast<Primitive>();
			}
		}

		public IEnumerable<Type> NonprimitiveTypes
		{
			get
			{
				return mTypes.Values.Where((x) => !(x is Primitive));
			}
		}

		public IReadOnlyDictionary<byte, RequestType> RequestTypesByMajorOpcode
		{
			get
			{
				return mRequestTypes.ToDictionary((x) => x.MajorOpcode);
			}
		}

		public IReadOnlyDictionary<byte, EventType> EventTypesByResponseType
		{
			get
			{
				return mEventTypes.ToDictionary((x) => x.ResponseType);
			}
		}

		public IReadOnlyDictionary<string, EventOriginalType> EventOriginalTypesByName
		{
			get
			{
				return mEventTypes.Where((x) => x is EventOriginalType).Cast<EventOriginalType>().ToDictionary((x) => x.Name);
			}
		}

		public IReadOnlyDictionary<string, Type> TypesByName
		{
			get
			{
				return mTypes;
			}
		}

		public IReadOnlyDictionary<string, Primitive> PrimitivesByName
		{
			get
			{
				return mTypes.Values.Where((x) => x is Primitive).Cast<Primitive>().ToDictionary((x) => x.Name);
			}
		}

		public IReadOnlyDictionary<string, Enum> EnumsByName
		{
			get
			{
				return mTypes.Values.Where((x) => x is Enum).Cast<Enum>().ToDictionary((x) => x.Name);
			}
		}

		public IReadOnlyDictionary<string, XidUnion> XidUnionsByName
		{
			get
			{
				return mTypes.Values.Where((x) => x is XidUnion).Cast<XidUnion>().ToDictionary((x) => x.Name);
			}
		}

		public IReadOnlyDictionary<string, XidOriginalType> XidOriginalTypesByName
		{
			get
			{
				return mTypes.Values.Where((x) => x is XidOriginalType).Cast<XidOriginalType>().ToDictionary((x) => x.Name);
			}
		}

		public Protocol(XElement xml)
		{
			AddPrimitives();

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

			// HACK: Use Two-Step Construction Instead
			List<XElement> elementsToTryAgain = new List<XElement>();

			foreach (var element in xml.Elements())
			{
				try
				{
					ProcessElement(element, unknownElementNames);
				}
				catch (KeyNotFoundException)
				{
					elementsToTryAgain.Add(element);
				}
			}

			foreach (var element in elementsToTryAgain)
				ProcessElement(element, unknownElementNames);

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Protocol Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Protocol Element Name: " + unknownElementName.ToString());
		}

		private void ProcessElement(XElement element, HashSet<XName> unknownElementNames)
		{
			var elementName = element.Name;

			if (elementName == RequestType.XmlName)
				mRequestTypes.Add(new RequestType(this, element));
			else if (ErrorType.GetIsXmlName(elementName))
				mErrorTypes.Add(ErrorType.FromXml(this, element));
			else if (EventType.GetIsXmlName(elementName))
				mEventTypes.Add(EventType.FromXml(this, element));
			else if (Type.GetIsXmlName(elementName))
				AddType(Type.FromXml(this, element));
			else
				unknownElementNames.Add(elementName);
		}

		private void AddType(Type type)
		{
			mTypes.Add(type.Name, type);
		}

		private void AddPrimitives()
		{
			AddType(new Primitive("void", 1));
			AddType(new Primitive("char", 1));
			AddType(new Primitive("BYTE", 1));
			AddType(new Primitive("INT8", 1));
			AddType(new Primitive("INT16", 2));
			AddType(new Primitive("INT32", 4));
			AddType(new Primitive("CARD8", 1));
			AddType(new Primitive("CARD16", 2));
			AddType(new Primitive("CARD32", 4));
			AddType(new Primitive("BOOL", 1));
		}
	}
}
