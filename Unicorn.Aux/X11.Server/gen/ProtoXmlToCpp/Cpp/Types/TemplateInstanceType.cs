using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class TemplateInstanceType :
		Type
	{
		public sealed override string BaseName
		{
			get
			{
				StringBuilder builder = new StringBuilder();

				builder.Append(Template).Append("<");

				bool first = true;
				foreach (var argument in mArguments)
				{
					if (first)
						first = false;
					else
						builder.Append(", ");

					builder.Append(argument);
				}

				builder.Append(">");

				return builder.ToString();
			}
		}

		public sealed override string Prefix
		{
			get
			{
				return "";
			}
		}

		public sealed override string Suffix
		{
			get
			{
				return "";
			}
		}

		public QualifiedIdentifier Template { get; set; }

		private List<TemplateArgument> mArguments;

		public TemplateInstanceType(QualifiedIdentifier template, IEnumerable<TemplateArgument> arguments)
		{
			Template = template;
			mArguments = new List<TemplateArgument>(arguments);
		}

		public TemplateInstanceType(QualifiedIdentifier template, params TemplateArgument[] arguments) :
			this(template, (IEnumerable<TemplateArgument>)arguments)
		{
		}
	}
}
