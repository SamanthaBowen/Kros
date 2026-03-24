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
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public struct QualifiedIdentifier
	{
		public static implicit operator QualifiedIdentifier(Identifier identifier)
		{
			return new QualifiedIdentifier(identifier);
		}

		public static implicit operator QualifiedIdentifier(string str)
		{
			return new QualifiedIdentifier(new Identifier(str));
		}

		public IScope Qualifier { get; set; }
		public Identifier Identifier { get; set; }

		public QualifiedIdentifier(IScope qualifier, Identifier identifier) :
			this()
		{
			Qualifier = qualifier;
			Identifier = identifier;
		}

		public QualifiedIdentifier(Identifier identifier) :
			this()
		{
			Qualifier = null;
			Identifier = identifier;
		}

		public override string ToString()
		{
			return
				(Qualifier != null) ?
					(Qualifier.ToString() + "::" + Identifier.ToString()) :
					Identifier.ToString();
		}
	}
}
