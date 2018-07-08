using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class TemplateInstanceType :
		IType
	{
		private List<ITemplateArgument> mArguments;

		public string BaseName
		{
			get
			{
				StringBuilder builder = new StringBuilder();

				builder.Append(Template.Identifier).Append("<");

				bool first = true;
				foreach (var arg in Arguments)
				{
					if (first)
						first = false;
					else
						builder.Append(", ");

					builder.Append(arg.ToString());
				}

				builder.Append(">");

				return builder.ToString();
			}
		}

		public string Prefix
		{
			get
			{
				return "";
			}
		}

		public string Suffix
		{
			get
			{
				return "";
			}
		}

		public ITemplate<IType> Template { get; set; }

		public IEnumerable<ITemplateArgument> Arguments
		{
			get
			{
				return mArguments;
			}
		}

		public TemplateInstanceType(ITemplate<IType> template, IEnumerable<ITemplateArgument> arguments)
		{
			Template = template;
			mArguments = new List<ITemplateArgument>(arguments);
		}
	}
}
