using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	/// <summary>
	/// Represents a C++ meta object that can be named, such as template class instances.
	/// </summary>
	public interface INameable
	{
		string GetName(IScope scope = null);
	}
}
