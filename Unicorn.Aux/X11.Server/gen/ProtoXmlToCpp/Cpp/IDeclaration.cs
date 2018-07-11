using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	/// <summary>
	/// Represents a C++ meta object that is declared by the programmer.
	/// </summary>
	public interface IDeclaration :
		IScoped<INameableScope>, INameable
	{
		Identifier Identifier { get; }
	}
}
