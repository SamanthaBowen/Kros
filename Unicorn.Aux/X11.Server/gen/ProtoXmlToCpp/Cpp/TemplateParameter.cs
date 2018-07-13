using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class TemplateParameter
	{
		public Identifier Identifier { get; set; }
		public ITemplateParameterType Type { get; set; }

		internal TemplateParameter(Identifier identifier, ITemplateParameterType type)
		{
			Identifier = identifier;
			Type = type;
		}

		public string GetName(IScope scope = null)
		{
			// TODO: Use scope?

			return Identifier;
		}
	}
}
