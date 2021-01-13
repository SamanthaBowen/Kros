using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface ITemplateDeclaration
	{
		IEnumerable<TemplateParameter> TemplateParameters { get; }

		TemplateParameter AddTemplateParameter(Identifier identifier, ITemplateParameterType type);
	}
}
