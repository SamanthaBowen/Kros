#ifndef Kros_Aux_X11_Protocol_Requests_18_ChangeProperty_hpp
#define Kros_Aux_X11_Protocol_Requests_18_ChangeProperty_hpp

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Any.hpp"
#include "Kros/Aux/X11/Atoms/Atom.hpp"
#include "Kros/Aux/X11/Resources/Window.hpp"
#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	enum ChangePropertyMode :
		uint8_t
	{
		Replace	= 0,
		Prepend	= 1,
		Append	= 2,
	};

	class ChangeProperty final :
		public Request
	{
		public:
			class Reply;

			ChangeProperty(Client &client, const LowProtocol::RawRequest &request);

			Window *GetWindow() const;
			Atom *GetProperty() const;
			ChangePropertyMode GetMode() const;
			const Any &GetValue() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			ChangePropertyMode mMode;
			Window *mWindow;
			Atom *mProperty;
			Any mValue;
			std::array<uint8_t, 3> mPad;
	};

	inline Window *ChangeProperty::GetWindow() const
	{
		return mWindow;
	}

	inline Atom *ChangeProperty::GetProperty() const
	{
		return mProperty;
	}

	inline ChangePropertyMode ChangeProperty::GetMode() const
	{
		return mMode;
	}

	inline const Any &ChangeProperty::GetValue() const
	{
		return mValue;
	}
}

#endif
