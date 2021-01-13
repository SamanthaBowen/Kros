using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclaredMemberFunctionGroup :
		IFunctionDeclarationGroup<IDeclaredMemberFunctionOverload>,	// Declared
		IMemberFunctionGroup,										// Member
		IFunctionGroup<IDeclaredMemberFunctionOverload>, 			// Function Group
		IMemberFunctionDeclarationGroup								// Declaration+Member
	{
	}
}
