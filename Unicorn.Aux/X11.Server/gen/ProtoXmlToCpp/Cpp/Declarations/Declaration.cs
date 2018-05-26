using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class Declaration
	{
		public QualifiedIdentifier Name { get; set; }

		public Declaration(QualifiedIdentifier name)
		{
			Name = name;
		}

		public sealed override string ToString()
		{
			return ToString(0);
		}

		public abstract string ToString(int indent);
	}
}
