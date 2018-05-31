using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class StructDefinition :
		DeclarationScopeDefinition
	{
		public StructDefinition(QualifiedIdentifier name) :
			base(name)
		{
			// TODO: 
		}

		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("struct ").Append(Name).Append('\n');

			builder.Append('\t', indent);
			builder.Append("{").Append('\n');

			foreach (var declaration in mDeclarations)
			{
				builder.Append(declaration.ToString(indent + 1)).Append('\n');
			}

			builder.Append('\t', indent);
			builder.Append("};");

			return builder.ToString();
		}
	}
}
