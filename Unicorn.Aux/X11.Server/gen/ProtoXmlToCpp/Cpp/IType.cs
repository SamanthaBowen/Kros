using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IType :
		ITemplateArgument
	{
		string BaseName { get; }
		string Prefix { get; }
		string Suffix { get; }
	}
}
