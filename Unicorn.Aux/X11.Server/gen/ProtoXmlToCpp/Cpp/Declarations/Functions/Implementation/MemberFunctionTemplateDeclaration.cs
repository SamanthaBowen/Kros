using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberFunctionTemplateDeclaration :
		MemberFunctionDeclaration, IMemberFunctionTemplateDeclaration
	{
		private List<TemplateParameter> mTemplateParameters = new List<TemplateParameter>();

		public IEnumerable<TemplateParameter> TemplateParameters
		{
			get
			{
				return mTemplateParameters;
			}
		}

		internal MemberFunctionTemplateDeclaration
		(
			IClassDeclaration parent, Identifier identifier,
			IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		) :
			base(parent, identifier, null, isStatic, accessibility)
		{
			AddTemplateParameters(templateParameters);
		}

		public TemplateParameter AddTemplateParameter(Identifier identifier, ITemplateParameterType type)
		{
			TemplateParameter templateParameter = new TemplateParameter(identifier, type);
			mTemplateParameters.Add(templateParameter);
			return templateParameter;
		}

		public void AddTemplateParameters(IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters)
		{
			foreach (var param in templateParameters)
				AddTemplateParameter(param.Key, param.Value);
		}
	}
}
