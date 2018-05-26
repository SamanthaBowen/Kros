using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class FunctionDefinition :
		Declaration
	{
		public Type ReturnType { get; set; }
		private List<Parameter> mParameters = new List<Parameter>();
		public Body Body { get; set; }

		public FunctionDefinition(QualifiedIdentifier name) :
			base(name)
		{
			Body = new Body();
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

			builder.Append(")").Append('\n');

			builder.Append(Body.ToString(indent));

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
