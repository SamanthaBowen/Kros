using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public interface IStructoid :
		IType
	{
		IEnumerable<Member> Members { get; }
	}
}
