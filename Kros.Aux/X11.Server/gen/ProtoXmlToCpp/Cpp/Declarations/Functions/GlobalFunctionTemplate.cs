/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalFunctionTemplate :
		FunctionDeclaration<Namespace>, IGlobalFunctionOverload, IDeclaredFunctionTemplate
	{
		private List<TemplateParameter> mTemplateParamaters = new List<TemplateParameter>();

		public IEnumerable<TemplateParameter> TemplateParameters
		{
			get
			{
				return mTemplateParamaters;
			}
		}

		public GlobalFunctionTemplate(Identifier identifier) :
			this(null, identifier)
		{
		}

		public GlobalFunctionTemplate(Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters) :
			this(null, identifier, templateParameters)
		{
		}

		internal GlobalFunctionTemplate(Namespace parent, Identifier identifier) :
			base(parent, identifier, null)
		{
		}

		internal GlobalFunctionTemplate(Namespace parent, Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters) :
			base(parent, identifier, null)
		{
			AddTemplateParameters(templateParameters);
		}

		public TemplateParameter AddTemplateParameter(Identifier identifier, ITemplateParameterType type)
		{
			TemplateParameter templateParameter = new TemplateParameter(identifier, type);
			mTemplateParamaters.Add(templateParameter);
			return templateParameter;
		}

		public void AddTemplateParameters(IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters)
		{
			foreach (var templateParam in templateParameters)
				AddTemplateParameter(templateParam.Key, templateParam.Value);
		}

		public IFunction MakeInstance(IEnumerable<ITemplateArgument> templateArguments)
		{
			return new GlobalTemplateInstanceFunction(this, templateArguments);
		}
	}
}
