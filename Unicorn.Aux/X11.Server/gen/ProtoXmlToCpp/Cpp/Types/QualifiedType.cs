using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class QualifiedType :
		Type
	{
		public sealed override string BaseName
		{
			get
			{
				return Identifier.ToString();
			}
		}

		public sealed override string Prefix
		{
			get
			{
				return "";
			}
		}

		public sealed override string Suffix
		{
			get
			{
				return "";
			}
		}

		public QualifiedIdentifier Identifier { get; set; }

		public QualifiedType(QualifiedIdentifier identifier)
		{
			Identifier = identifier;
		}

		public QualifiedType(Type qualifier, Identifier identifier)
		{
			Identifier = new QualifiedIdentifier(qualifier, identifier);
		}

		public QualifiedType(Identifier identifier)
		{
			Identifier = new QualifiedIdentifier(identifier);
		}

		public QualifiedType(string identifier)
		{
			Identifier = new Identifier(identifier);
		}
	}
}
