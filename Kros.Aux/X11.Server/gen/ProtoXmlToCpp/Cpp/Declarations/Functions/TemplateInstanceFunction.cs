using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
