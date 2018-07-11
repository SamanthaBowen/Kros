using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface ITemplate<out T> :
		INameable
	{
		T MakeInstance(IEnumerable<ITemplateArgument> arguments);
	}
}
