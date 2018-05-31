using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class Structure
	{
		private List<Member> mMembers = new List<Member>();

		public IEnumerable<Member> Members
		{
			get
			{
				return mMembers;
			}
		}

		public Structure(Protocol protocol, XElement xml)
		{
			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (Member.GetIsXmlName(elementName))
					mMembers.Add(Member.FromXml(protocol, element));
			}
		}
	}
}
