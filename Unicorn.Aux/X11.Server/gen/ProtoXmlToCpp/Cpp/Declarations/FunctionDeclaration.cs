using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class FunctionDeclaration :
		Declaration
	{
		public Type ReturnType { get; set; }
		private List<Parameter> mParameters = new List<Parameter>();

		public FunctionDeclaration(QualifiedIdentifier name) :
			base(name)
		{
		}

		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(ReturnType).Append(" ").Append(Name).Append("(");

			bool first = true;
			foreach (var parameter in mParameters)
			{
				if (first)
					first = false;
				else
					builder.Append(", ");

				builder.Append(parameter);
			}

			builder.Append(");");

			return builder.ToString();
		}

		public Parameter AddParameter(Identifier name, Type type)
		{
			var parameter = new Parameter(name, type);

			mParameters.Add(parameter);
			return parameter;
		}
	}
}
