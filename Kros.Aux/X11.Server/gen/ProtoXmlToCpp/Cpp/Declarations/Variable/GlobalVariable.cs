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

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalVariable :
		VariableDeclaration<Namespace>, IGlobalDeclaration, IDeclaredVariable
	{
		public VariableDefinition Definition
		{
			get
			{
				return mDefinition;
			}
		}

		public GlobalVariable(Identifier identifier, IType type) :
			this(null, identifier, type)
		{
		}

		internal GlobalVariable(Namespace parent, Identifier identifier, IType type) :
			base(parent, identifier, type)
		{
		}

		public new VariableDefinition Define()
		{
			return base.Define();
		}
	}
}
