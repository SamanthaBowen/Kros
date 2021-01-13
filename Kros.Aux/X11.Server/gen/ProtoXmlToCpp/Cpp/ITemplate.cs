using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface ITemplate<out T> :
		INameable
	{
		IEnumerable<TemplateParameter> TemplateParameters { get; }

		T MakeInstance(IEnumerable<ITemplateArgument> templateArguments);
	}
}
