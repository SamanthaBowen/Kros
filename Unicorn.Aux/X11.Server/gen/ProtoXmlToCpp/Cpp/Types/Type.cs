using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class Type :
		TemplateArgument
	{
		public abstract string BaseName { get; }
		public abstract string Prefix { get; }
		public abstract string Suffix { get; }

		public sealed override string ToString()
		{
			return BaseName + Prefix + Suffix;
		}

		public QualifiedIdentifier IdentifyInside(Identifier identifier)
		{
			return new QualifiedIdentifier(this, identifier);
		}

		public Reference ReferInside(Identifier identifier)
		{
			return new Reference(IdentifyInside(identifier));
		}

		public PointerType MakePointerType()
		{
			return new PointerType(this);
		}

		public ArrayType MakeArrayType()
		{
			return new ArrayType(this);
		}

		public ArrayType MakeArrayType(int length)
		{
			return new ArrayType(this, length);
		}

		public ArrayType MakeArrayType(ulong length)
		{
			return new ArrayType(this, length);
		}
	}
}
