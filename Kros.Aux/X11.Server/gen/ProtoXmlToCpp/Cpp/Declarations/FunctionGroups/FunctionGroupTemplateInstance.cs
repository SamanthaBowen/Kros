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

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class FunctionGroupTemplateInstance :
		IReferable
	{
		private List<ITemplateArgument> mTemplateArguments;

		public IFunctionGroup FunctionGroup { get; set; }

		public IEnumerable<ITemplateArgument> TemplateArguments
		{
			get
			{
				return mTemplateArguments;
			}
		}

		public FunctionGroupTemplateInstance(IFunctionGroup functionGroup, IEnumerable<ITemplateArgument> templateArguments)
		{
			FunctionGroup = functionGroup;
			mTemplateArguments = new List<ITemplateArgument>(templateArguments);
		}

		public override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append(FunctionGroup.GetName(scope)).Append("<");

			bool first = true;
			foreach (var arg in TemplateArguments)
			{
				if (first)
					first = false;
				else
					builder.Append(", ");

				builder.Append(arg.GetName(scope));
			}

			builder.Append(">");

			return builder.ToString();
		}
	}
}
