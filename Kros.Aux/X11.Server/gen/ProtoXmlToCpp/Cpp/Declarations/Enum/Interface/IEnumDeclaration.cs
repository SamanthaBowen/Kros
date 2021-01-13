using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	/// <summary>
	/// Represents a C++ enum (or enum class) declaration, such as a nested 
	/// enum of a class template.
	/// </summary>
	public interface IEnumDeclaration :
		IDeclaration, INameableScope
	{
		EnumDefinition Definition { get; }
		bool IsEnumClass { get; set; }
		IType UnderlyingType { get; set; }

		EnumDefinition Define();
	}
}
