using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class NamespaceDefinition :
		DeclarationScopeDefinition
	{
		public NamespaceDefinition(QualifiedIdentifier name) :
			base(name)
		{
		}

		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("namespace ").Append(Name).Append('\n');

			builder.Append('\t', indent);
			builder.Append("{").Append('\n');

			if (mDeclarations.Count == 1 && mDeclarations.First() is NamespaceDefinition)
			{
				builder.Append(mDeclarations.First().ToString(indent)).Append('\n');
			}
			else
			{
				bool first = true;

				foreach (var declaration in mDeclarations)
				{
					if (first)
						first = false;
					else
						builder.Append('\t', indent).Append('\t').Append('\n');

					builder.Append(declaration.ToString(indent + 1)).Append('\n');
				}
			}

			builder.Append('\t', indent);
			builder.Append("}");

			return builder.ToString();
		}

		public NamespaceDefinition DefineNamespace(QualifiedIdentifier identifier)
		{
			var declaration = new NamespaceDefinition(identifier);

			mDeclarations.Add(declaration);
			return declaration;
		}
	}
}
