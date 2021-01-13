using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class ClassTemplateDeclaration
	<
		TParent
	> :
		ClassDeclaration
		<
			TParent,
			IMemberClassDeclaration,
			IMemberEnumDeclaration,
			IMemberVariableDeclaration,
			IMemberFunctionDeclaration,
			IMemberFunctionTemplateDeclaration,
			IMemberFunctionDeclarationGroup,
			IMemberFunctionDeclaration,
			MemberFunctionDeclarationGroup
		>,
		IClassTemplateDeclaration
		where TParent : class, INameableScope
	{
		private List<TemplateParameter> mTemplateParameters = new List<TemplateParameter>();

		public IEnumerable<TemplateParameter> TemplateParameters
		{
			get
			{
				return mTemplateParameters;
			}
		}

		internal ClassTemplateDeclaration(TParent parent, Identifier identifier, ClassType classType) :
			base(parent, identifier, classType)
		{
		}

		public TemplateParameter AddTemplateParameter(Identifier identifier, ITemplateParameterType type)
		{
			var templateParameter = new TemplateParameter(identifier, type);

			mTemplateParameters.Add(templateParameter);
			return templateParameter;
		}
	}
}
