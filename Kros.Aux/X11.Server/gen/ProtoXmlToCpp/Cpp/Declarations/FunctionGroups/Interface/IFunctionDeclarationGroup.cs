using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IFunctionDeclarationGroup :
		INameable
	{
		IEnumerable<IFunctionDeclaration> Overloads { get; }
	}

	public interface IFunctionDeclarationGroup<out TFunctionDeclaration> :
		IFunctionDeclarationGroup
		where TFunctionDeclaration : IFunctionDeclaration
	{
		new IEnumerable<TFunctionDeclaration> Overloads { get; }
	}
}
