using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ClassDefinition
	{
		private IClassDeclaration mDeclaration;

		private List<ClassBase> mBases = new List<ClassBase>();
		private List<IMemberDeclaration> mMembers = new List<IMemberDeclaration>();
		private Accessibility mCurrentAccessibility = Accessibility.Default;

		public IEnumerable<ClassBase> Bases
		{
			get
			{
				return mBases;
			}
		}

		public IEnumerable<IMemberDeclaration> Members
		{
			get
			{
				return mMembers;
			}
		}

		internal ClassDefinition(IClassDeclaration declaration)
		{
			mDeclaration = declaration;
		}

		public ClassBase AddBase(IClass type)
		{
			return AddBase(type, Accessibility.Public);
		}

		public ClassBase AddBase(IClass type, Accessibility accessibility)
		{
			var declaration = new ClassBase(type, accessibility);

			mBases.Add(declaration);
			return declaration;
		}
	}
}
