using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class FunctionDefinition
	{
		private IFunctionDeclaration mDeclaration;

		public Body Body { get; private set; }

		internal FunctionDefinition(IFunctionDeclaration declaration)
		{
			mDeclaration = declaration;
			Body = new Body(mDeclaration, 0);
		}

		/* TODO:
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
		*/
	}
}
