#ifndef Unicorn_InternalTools_RemoteSkeleton_bool64_hpp
#define Unicorn_InternalTools_RemoteSkeleton_bool64_hpp

namespace Unicorn::InternalTools::RemoteSkeleton
{
	// TODO: Move to Utils::Layout?
	class bool64
	{
		public:
			constexpr bool64(bool value) :
				mValue(value)
			{
			}

			constexpr operator bool() const
			{
				return bool(mValue);
			}
		private:
			uint64_t mValue;
	};

	static_assert(std::is_standard_layout<bool64>::value and sizeof(bool64) == sizeof(uint64_t));
}

#endif
