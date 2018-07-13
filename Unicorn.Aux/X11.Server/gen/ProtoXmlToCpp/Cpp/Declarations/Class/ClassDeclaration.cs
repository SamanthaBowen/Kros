using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class ClassDeclaration
	<
		TParent,
		TMemberClassDeclaration,
		TMemberEnumDeclaration,
		TMemberVariableDeclaration,
		TMemberFunctionDeclaration
	> :
		IClassDeclaration
		where TParent : class, INameableScope
		where TMemberClassDeclaration : IMemberClassDeclaration
		where TMemberEnumDeclaration : IMemberEnumDeclaration
		where TMemberVariableDeclaration : IMemberVariableDeclaration
		where TMemberFunctionDeclaration : IMemberFunctionDeclaration
	{
		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }

		public IClassDefinition
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		Definition { get; private set; } = null;

		public ClassType ClassType { get; set; }

		INameableScope IScoped<INameableScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		IClassDefinition IClassDeclaration.Definition
		{
			get
			{
				return Definition;
			}
		}

		internal ClassDeclaration(TParent parent, Identifier identifier, ClassType classType)
		{
			Parent = parent;
			Identifier = identifier;
			ClassType = classType;
		}

		public sealed override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			if ((Parent == null) || (scope?.IsUsing(Parent) ?? false))
				return Identifier;
			else
				return Parent.GetName(scope) + "::" + Identifier;
		}

		public bool IsUsing(INameable nameable)
		{
			if (this == nameable)
				return true;
			else
				return Parent?.IsUsing(nameable) ?? false;
		}

		public
		IClassDefinition
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition =
				new ClassDefinition
				<
					TParent,
					TMemberClassDeclaration,
					TMemberEnumDeclaration,
					TMemberVariableDeclaration,
					TMemberFunctionDeclaration
				>
				(this);

			return Definition;
		}

		IClassDefinition IClassDeclaration.Define()
		{
			return Define();
		}

		internal abstract TMemberClassDeclaration ConstructClass(Identifier identifier, ClassType classType, Accessibility accessibility);
		internal abstract TMemberEnumDeclaration ConstructEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility);
		internal abstract TMemberVariableDeclaration ConstructVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility);
		internal abstract TMemberFunctionDeclaration ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility);
	}
}
