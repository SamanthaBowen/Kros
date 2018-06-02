using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class VariableDeclaration :
		Declaration
	{
		public Type Type { get; set; }

		public VariableDeclaration(QualifiedIdentifier name, Type type) :
			base(name)
		{
			Type = type;
		}

		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(Type.BaseName).Append(" ").Append(Type.Prefix).Append(Name).Append(Type.Suffix).Append(";");

			return builder.ToString();
		}
	}
}
