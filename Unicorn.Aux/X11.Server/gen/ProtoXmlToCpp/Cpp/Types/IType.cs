using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IType :
		INameable, ITemplateArgument, ITemplateParameterType
	{
		string Prefix { get; }
		string Suffix { get; }

		string GetBaseName(IScope scope = null);
	}
}
