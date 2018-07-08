using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMember :
		IDeclared
	{
		Accessibility Accessibility { get; }
	}
}
