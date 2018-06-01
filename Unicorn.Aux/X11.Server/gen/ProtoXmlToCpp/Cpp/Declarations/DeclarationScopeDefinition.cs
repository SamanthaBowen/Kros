using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class DeclarationScopeDefinition :
		Declaration
	{
		protected List<Declaration> mDeclarations = new List<Declaration>();

		public DeclarationScopeDefinition(QualifiedIdentifier name) :
			base(name)
		{
		}

		public EnumClassDefinition DefineEnumClass(QualifiedIdentifier identifier, Type underlyingType)
		{
			var declaration = new EnumClassDefinition(identifier, underlyingType);

			mDeclarations.Add(declaration);
			return declaration;
		}

		public ClassDefinition DefineStruct(QualifiedIdentifier identifier)
		{
			var declaration = new ClassDefinition(identifier, ClassType.Struct);

			mDeclarations.Add(declaration);
			return declaration;
		}

		public VariableDeclaration DeclareVariable(QualifiedIdentifier identifier, Type type)
		{
			var declaration = new VariableDeclaration(identifier, type);

			mDeclarations.Add(declaration);
			return declaration;
		}

		public FunctionDeclaration DeclareFunction(QualifiedIdentifier identifier)
		{
			var declaration = new FunctionDeclaration(identifier);

			mDeclarations.Add(declaration);
			return declaration;
		}

		public T AddDeclaration<T>(T declaration)
			where T : Declaration
		{
			mDeclarations.Add(declaration);
			return declaration;
		}
	}
}
