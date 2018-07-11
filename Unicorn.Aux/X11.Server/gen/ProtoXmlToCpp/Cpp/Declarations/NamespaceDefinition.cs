using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class NamespaceDefinition
	{
		private Namespace mDeclaration;
		private List<IGlobalDeclaration> mChildren = new List<IGlobalDeclaration>();

		public IEnumerable<IGlobalDeclaration> Children
		{
			get
			{
				return mChildren;
			}
		}

		internal NamespaceDefinition(Namespace declaration)
		{
			mDeclaration = declaration;
		}

		public Namespace CreateNamespace(Identifier identifier)
		{
			var child = new Namespace(mDeclaration, identifier);

			mChildren.Add(child);
			return child;
		}

		public GlobalClass CreateClass(Identifier identifier, ClassType classType = ClassType.Class)
		{
			var child = new GlobalClass(mDeclaration, identifier, classType);

			mChildren.Add(child);
			return child;
		}

		public GlobalClass CreateStruct(Identifier identifier)
		{
			return CreateClass(identifier, ClassType.Struct);
		}

		public GlobalClassTemplate CreateClassTemplate(Identifier identifier, ClassType classType = ClassType.Class)
		{
			var child = new GlobalClassTemplate(mDeclaration, identifier, classType);

			mChildren.Add(child);
			return child;
		}

		public GlobalClassTemplate CreateStructTemplate(Identifier identifier)
		{
			return CreateClassTemplate(identifier, ClassType.Struct);
		}

		public GlobalEnum CreateEnum(Identifier identifier, bool isEnumClass)
		{
			var child = new GlobalEnum(mDeclaration, identifier, isEnumClass);

			mChildren.Add(child);
			return child;
		}

		public GlobalEnum CreateEnumClass(Identifier identifier)
		{
			return CreateEnum(identifier, true);
		}

		public GlobalVariable CreateVariable(Identifier identifier, IType type)
		{
			var child = new GlobalVariable(mDeclaration, identifier, type);

			mChildren.Add(child);
			return child;
		}
	}
}
