using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
