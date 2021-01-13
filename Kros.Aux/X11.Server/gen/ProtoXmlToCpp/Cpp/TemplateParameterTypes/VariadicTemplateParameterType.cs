using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class VariadicTemplateParameterType :
		ITemplateParameterType
	{
		public ITemplateParameterType ElementType { get; private set; }

		public VariadicTemplateParameterType(ITemplateParameterType elementType)
		{
			ElementType = elementType;
		}

		public sealed override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			return ElementType.GetName(scope) + "...";
		}
	}
}
