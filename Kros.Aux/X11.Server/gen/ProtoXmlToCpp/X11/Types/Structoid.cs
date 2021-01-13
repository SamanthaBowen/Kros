using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public abstract class Structoid :
		Type, IStructoid
	{
		protected static new bool SupportsAttribute(XName attributeName)
		{
			if (Type.SupportsAttribute(attributeName))
				return true;

			return false;
		}

		protected static new bool SupportsElement(XName elementName)
		{
			if (Type.SupportsElement(elementName))
				return true;
			else if (Member.GetIsXmlName(elementName))
				return true;

			return false;
		}

		private Structure mStructure;

		public IEnumerable<Member> Members
		{
			get
			{
				return mStructure.Members;
			}
		}

		protected Structoid(Protocol protocol, XElement xml) :
			base(xml)
		{
			mStructure = new Structure(protocol, xml);
		}
	}
}
