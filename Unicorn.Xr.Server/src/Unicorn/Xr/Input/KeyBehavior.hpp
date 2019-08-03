#ifndef Unicorn_Xr_Input_KeyBehavior
#define Unicorn_Xr_Input_KeyBehavior

#include <tuple>
#include "KeyLevelBehaviors.hpp"

namespace Unicorn::Xr::Input
{
	class KeyBehavior
	{
		public:
			template <typename T0, typename T1, typename T2, typename T3>
			KeyBehavior
			(
				bool capsLockShifts, bool isNumPadKey,
				T0 &&level0,
				T1 &&level1,
				T2 &&level2,
				T3 &&level3
			);

			template <typename... T0, typename... T1, typename... T2, typename... T3>
			KeyBehavior
			(
				bool capsLockShifts,
				bool isNumPadKey,
				std::tuple<T0...> level0Args,
				std::tuple<T1...> level1Args,
				std::tuple<T2...> level2Args,
				std::tuple<T3...> level3Args
			);

			constexpr bool GetCapsLockShifts() const;
			constexpr bool GetIsNumPadKey() const;

			constexpr const KeyLevelBehavior &GetLevel0() const;
			constexpr const KeyLevelBehavior &GetLevel1() const;
			constexpr const KeyLevelBehavior &GetLevel2() const;
			constexpr const KeyLevelBehavior &GetLevel3() const;

			constexpr const KeyLevelBehavior &operator[](uint8_t level) const;
		private:
			bool mCapsLockShifts;
			bool mIsNumPadKey;
			KeyLevelBehaviorVariant mLevel0;
			KeyLevelBehaviorVariant mLevel1;
			KeyLevelBehaviorVariant mLevel2;
			KeyLevelBehaviorVariant mLevel3;

			template
			<
				typename... T0,
				typename... T1,
				typename... T2,
				typename... T3,
				size_t... I0,
				size_t... I1,
				size_t... I2,
				size_t... I3
			>
			KeyBehavior
			(
				bool capsLockShifts,
				bool isNumPadKey,
				std::tuple<T0...> level0Args,
				std::tuple<T1...> level1Args,
				std::tuple<T2...> level2Args,
				std::tuple<T3...> level3Args,
				std::index_sequence<I0...> is0,
				std::index_sequence<I1...> is1,
				std::index_sequence<I2...> is2,
				std::index_sequence<I3...> is3
			);
	};

	template<typename T0, typename T1, typename T2, typename T3>
	inline KeyBehavior::KeyBehavior
	(
		bool capsLockShifts, bool isNumPadKey,
		T0 &&level0,
		T1 &&level1,
		T2 &&level2,
		T3 &&level3
	) :
		mCapsLockShifts(capsLockShifts),
		mIsNumPadKey(isNumPadKey),
		mLevel0(std::forward<T0>(level0)),
		mLevel1(std::forward<T1>(level1)),
		mLevel2(std::forward<T2>(level2)),
		mLevel3(std::forward<T3>(level3))
	{
	}

	template <typename... T0, typename... T1, typename... T2, typename... T3>
	KeyBehavior::KeyBehavior
	(
		bool capsLockShifts,
		bool isNumPadKey,
		std::tuple<T0...> level0Args,
		std::tuple<T1...> level1Args,
		std::tuple<T2...> level2Args,
		std::tuple<T3...> level3Args
	) :
		KeyBehavior
		(
			capsLockShifts,
			isNumPadKey,
			level0Args,
			level1Args,
			level2Args,
			level3Args,
			std::make_index_sequence<sizeof...(T0)>(),
			std::make_index_sequence<sizeof...(T1)>(),
			std::make_index_sequence<sizeof...(T2)>(),
			std::make_index_sequence<sizeof...(T3)>()
		)
	{
	}

	template
	<
		typename... T0,
		typename... T1,
		typename... T2,
		typename... T3,
		size_t... I0,
		size_t... I1,
		size_t... I2,
		size_t... I3
	>
	KeyBehavior::KeyBehavior
	(
		bool capsLockShifts,
		bool isNumPadKey,
		std::tuple<T0...> level0Args,
		std::tuple<T1...> level1Args,
		std::tuple<T2...> level2Args,
		std::tuple<T3...> level3Args,
		std::index_sequence<I0...> is0,
		std::index_sequence<I1...> is1,
		std::index_sequence<I2...> is2,
		std::index_sequence<I3...> is3
	) :
		mCapsLockShifts(capsLockShifts),
		mIsNumPadKey(isNumPadKey),
		mLevel0(std::get<I0>(level0Args)...),
		mLevel1(std::get<I1>(level1Args)...),
		mLevel2(std::get<I2>(level2Args)...),
		mLevel3(std::get<I3>(level3Args)...)
	{
	}

	constexpr bool KeyBehavior::GetCapsLockShifts() const
	{
		return mCapsLockShifts;
	}

	constexpr bool KeyBehavior::GetIsNumPadKey() const
	{
		return mIsNumPadKey;
	}

	constexpr const KeyLevelBehavior &KeyBehavior::GetLevel0() const
	{
		return *mLevel0;
	}

	constexpr const KeyLevelBehavior &KeyBehavior::GetLevel1() const
	{
		return *mLevel1;
	}

	constexpr const KeyLevelBehavior &KeyBehavior::GetLevel2() const
	{
		return *mLevel2;
	}

	constexpr const KeyLevelBehavior &KeyBehavior::GetLevel3() const
	{
		return *mLevel3;
	}

	constexpr const KeyLevelBehavior &KeyBehavior::operator[](uint8_t level) const
	{
		switch (level)
		{
			case 0:
				return *mLevel0;
			case 1:
				return *mLevel1;
			case 2:
				return *mLevel2;
			case 3:
				return *mLevel3;
		}

		throw std::logic_error("Invalid Key Level");
	}
}

#endif
