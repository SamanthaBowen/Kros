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
