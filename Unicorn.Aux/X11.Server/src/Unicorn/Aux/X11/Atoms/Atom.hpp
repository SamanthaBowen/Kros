#ifndef Unicorn_Aux_X11_Atom_hpp
#define Unicorn_Aux_X11_Atom_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/IdentifiedObject.hpp"

namespace Unicorn::Aux::X11
{
	namespace detail
	{
		template <typename Object>
		class ObjectManager;

		class AtomManager;
	}

	// TODO: Rename to BuiltinAtomPurpose?
	enum class AtomPurpose :
		uint8_t
	{
		Selection			= 0x01,
		PropertyName		= 0x02,
		PropertyType		= 0x04,
		FontProperty		= 0x08,
		ClientMessageType	= 0x10,
		NotBuiltin			= 0x20,
	};

	constexpr AtomPurpose operator |(AtomPurpose lhs, AtomPurpose rhs)
	{
		return AtomPurpose(uint8_t(lhs) | uint8_t(rhs));
	}

	class Atom :
		public IdentifiedObject
	{
		friend class detail::ObjectManager<Atom>;
		friend class detail::AtomManager;

		public:
			const latin1 &GetName() const;
			AtomPurpose GetPurpose() const;
		private:
			latin1 mName;
			AtomPurpose mPurpose;

			Atom(uint32_t id, latin1 name, AtomPurpose purpose);
	};

	inline const latin1 &Atom::GetName() const
	{
		return mName;
	}

	inline AtomPurpose Atom::GetPurpose() const
	{
		return mPurpose;
	}
}

#endif
