using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Reference :
		Expression
	{
		public QualifiedIdentifier Identifier { get; set; }

		public Reference(QualifiedIdentifier identifier)
		{
			Identifier = identifier;
		}

		public override string ToString()
		{
			return Identifier.ToString();
		}
	}
}
