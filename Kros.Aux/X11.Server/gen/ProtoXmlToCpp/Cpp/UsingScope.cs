using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class UsingScope :
		IScope
	{
		private HashSet<INameable> mUsings = new HashSet<INameable>();

		public IEnumerable<INameable> Usings
		{
			get
			{
				return mUsings;
			}
		}

		public bool IsUsing(INameable nameable)
		{
			return mUsings.Contains(nameable);
		}

		public void AddUsing(INameable nameable)
		{
			mUsings.Add(nameable);
		}
	}
}
