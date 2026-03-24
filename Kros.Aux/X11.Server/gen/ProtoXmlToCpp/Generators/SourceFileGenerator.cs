/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;
using System.Text;

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Generators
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
