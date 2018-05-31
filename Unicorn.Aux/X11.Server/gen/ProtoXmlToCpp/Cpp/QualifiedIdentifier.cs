using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public struct QualifiedIdentifier
	{
		public static implicit operator QualifiedIdentifier(Identifier identifier)
		{
			return new QualifiedIdentifier(identifier);
		}

		public static implicit operator QualifiedIdentifier(string str)
		{
			return new QualifiedIdentifier(new Identifier(str));
		}

		public Type Qualifier { get; set; }
		public Identifier Identifier { get; set; }

		public QualifiedIdentifier(Type qualifier, Identifier identifier) :
			this()
		{
			Qualifier = qualifier;
			Identifier = identifier;
		}

		public QualifiedIdentifier(Identifier identifier) :
			this()
		{
			Qualifier = null;
			Identifier = identifier;
		}

		public override string ToString()
		{
			return
				(Qualifier != null) ?
					(Qualifier.ToString() + "::" + Identifier.ToString()) :
					Identifier.ToString();
		}

		public static implicit operator QualifiedIdentifier(Type v)
		{
			throw new NotImplementedException();
		}

		public TemplateInstanceType TemplateInstance(params TemplateArgument[] arguments)
		{
			return new TemplateInstanceType(this, arguments);
		}
	}
}
