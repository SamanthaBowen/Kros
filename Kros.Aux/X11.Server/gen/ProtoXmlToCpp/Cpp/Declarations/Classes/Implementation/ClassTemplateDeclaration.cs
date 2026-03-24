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
using System.Linq;
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
