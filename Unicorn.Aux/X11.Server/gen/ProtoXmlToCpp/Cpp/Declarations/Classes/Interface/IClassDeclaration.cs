using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public enum ClassType
	{
		Class,
		Struct
	}

	public static class ClassTypeUtilities
	{
		public static string GetKeyword(this ClassType classType)
		{
			switch (classType)
			{
				case ClassType.Class:
					return "class";
				case ClassType.Struct:
					return "struct";
				default:
					return "class";
			}
		}
	}

	/// <summary>
	/// Represents a C++ class declaration, such as a global class or a nested 
	/// class of a class template.
	/// </summary>
	public interface IClassDeclaration :
		IDeclaration, INameableScope
	{
		IClassDefinition Definition { get; }
		ClassType ClassType { get; set; }

		IMemberVariableDeclaration GetVariable(Identifier identifier);
		IMemberFunctionDeclarationGroup GetFunctionGroup(Identifier identifier);

		IClassDefinition Define();
	}
}
