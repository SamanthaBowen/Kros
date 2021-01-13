using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public interface IStructoid :
		IType
	{
		IEnumerable<Member> Members { get; }
	}
}
