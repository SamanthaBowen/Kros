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
	public class TemplateInstanceFunction<TFunctionTemplate> :
		IFunction
		where TFunctionTemplate : IFunctionTemplate
	{
		private List<ITemplateArgument> mTemplateArguments;

		public TFunctionTemplate Template { get; set; }

		public IEnumerable<ITemplateArgument> TemplateArguments
		{
			get
			{
				return mTemplateArguments;
			}
		}

		public TemplateInstanceFunction(TFunctionTemplate template, IEnumerable<ITemplateArgument> templateArguments)
		{
			Template = template;
			mTemplateArguments = new List<ITemplateArgument>(templateArguments);
		}

		public override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append(Template.GetName(scope)).Append("<");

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
