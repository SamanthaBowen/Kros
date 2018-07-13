using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMemberFunctionDeclaration :
		IFunctionDeclaration, IMemberDeclaration
	{
		bool IsStatic { get; }
	}
}
