using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class Type
	{
		public Reference ReferInside(Identifier identifier)
		{
			return new Reference(new QualifiedIdentifier(this, identifier));
		}
	}
}
