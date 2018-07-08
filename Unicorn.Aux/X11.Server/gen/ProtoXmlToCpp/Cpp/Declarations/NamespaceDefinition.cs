using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class NamespaceDefinition
	{
		private Namespace mDeclaration;
		private List<INamespaceScoped> mChildren = new List<INamespaceScoped>();

		public IEnumerable<INamespaceScoped> Children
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

		public Class CreateClass(Identifier identifier, ClassType classType = ClassType.Class)
		{
			var child = new Class(mDeclaration, identifier, classType);

			mChildren.Add(child);
			return child;
		}

		public Class CreateStruct(Identifier identifier)
		{
			return CreateClass(identifier, ClassType.Struct);
		}

		public ClassTemplate CreateClassTemplate(Identifier identifier, ClassType classType = ClassType.Class)
		{
			var child = new ClassTemplate(mDeclaration, identifier, classType);

			mChildren.Add(child);
			return child;
		}

		public EnumClass CreateEnumClass(Identifier identifier, IType underlyingType = null)
		{
			var child = new EnumClass(mDeclaration, identifier, underlyingType);

			mChildren.Add(child);
			return child;
		}

		public Function CreateFunction(Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters)
		{
			var child = new Function(mDeclaration, identifier, returnType, parameters);

			mChildren.Add(child);
			return child;
		}

		public Function CreateFunction(Identifier identifier, IType returnType, params KeyValuePair<Identifier, IType>[] parameters)
		{
			return CreateFunction(identifier, returnType, (IEnumerable<KeyValuePair<Identifier, IType>>)parameters);
		}
	}
}
