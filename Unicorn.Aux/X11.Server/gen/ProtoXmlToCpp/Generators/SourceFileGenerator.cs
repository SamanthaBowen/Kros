using System;
using System.Collections.Generic;
using System.Text;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Generators
{
	public abstract class SourceFileGenerator
	{
		protected StringBuilder AppendType(StringBuilder builder, Cpp.IScope scope, Cpp.IType type)
		{
			return builder.Append(type.GetBaseName(scope)).Append(type.Prefix).Append(type.Suffix);
		}

		protected StringBuilder AppendParameter(StringBuilder builder, Cpp.IScope scope, Cpp.Parameter parameter)
		{
			IType type = parameter.Type;

			return builder.Append(type.GetBaseName(scope)).Append(" ").Append(type.Prefix).Append(parameter.Identifier).Append(type.Suffix);
		}

		protected StringBuilder AppendParameters(StringBuilder builder, Cpp.IScope scope, IEnumerable<Cpp.Parameter> parameters)
		{
			builder.Append("(");

			bool first = true;
			foreach (var parameter in parameters)
			{
				if (first)
					first = false;
				else
					builder.Append(", ");

				AppendParameter(builder, scope, parameter);
			}

			builder.Append(")");
			return builder;
		}
	}
}
