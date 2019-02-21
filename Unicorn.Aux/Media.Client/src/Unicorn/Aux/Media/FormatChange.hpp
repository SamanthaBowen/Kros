#ifndef Unicorn_Aux_Media_FormatChange_hpp
#define Unicorn_Aux_Media_FormatChange_hpp

#include <typeindex>
#include <typeinfo>
#include <Unicorn/Utils/poly_flyweight.hpp>

#include "Message.hpp"
#include "StreamFormat.hpp"

namespace Unicorn::Aux::Media
{
	class FormatChange :
		public Message
	{
		public:
			class Format :
				public detail::MessageFormat_<FormatChange>
			{
				public:
					Format();

					virtual bool equals(const MessageFormat &other) const override;
					virtual size_t hash_code() const override;
					virtual MessageFormat *clone() const& override;
			};

			FormatChange(FormatChange &&other);
			FormatChange(const Utils::poly_flyweight<Format> &format);

			//Utils::poly_flyweight<Format> GetFormat() const;

			Utils::poly_flyweight<StreamFormat> GetStreamFormat() const;
			void SetStreamFormat(const Utils::poly_flyweight<StreamFormat> &streamFormat);
		private:
			Utils::poly_flyweight<StreamFormat> mStreamFormat;
	};

	inline FormatChange::Format::Format()
	{
	}

	inline bool FormatChange::Format::equals(const MessageFormat &other) const
	{
		return dynamic_cast<const FormatChange::Format *>(&other);
	}

	inline size_t FormatChange::Format::hash_code() const
	{
		return std::type_index(typeid(FormatChange)).hash_code();
	}

	inline MessageFormat *FormatChange::Format::clone() const&
	{
		return new FormatChange::Format();
	}

	/*
	inline Utils::poly_flyweight<FormatChange::Format> FormatChange::GetFormat() const
	{
		return FormatChange::Format();
	}
	*/

	inline Utils::poly_flyweight<StreamFormat> FormatChange::GetStreamFormat() const
	{
		return mStreamFormat;
	}

	inline void FormatChange::SetStreamFormat(const Utils::poly_flyweight<StreamFormat> &streamFormat)
	{
		mStreamFormat = streamFormat;
	}
}

#endif
