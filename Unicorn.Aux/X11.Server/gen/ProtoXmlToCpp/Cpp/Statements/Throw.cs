using System;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Throw :
		Statement
	{
		public Expression Exception { get; set; }

		public Throw(Expression exception)
		{
			Exception = exception;
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("throw ").Append(Exception.GetName(scope)).Append(";");

			return builder.ToString();
		}
	}
}
