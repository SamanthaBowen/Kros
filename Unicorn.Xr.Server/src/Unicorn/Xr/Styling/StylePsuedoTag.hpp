#ifndef Unicorn_Xr_Styling_StylePsuedoTag_hpp
#define Unicorn_Xr_Styling_StylePsuedoTag_hpp

#include <bitset>
#include <Unicorn/Utils/array_view.hpp>

namespace Unicorn::Xr::Widgets
{
	class Widget;
}

namespace Unicorn::Xr::Styling
{
	enum class StylePsuedoTag
	{
		// General
		UserArrangeable,
		
		// Widgets with Direction
		DirectionHorizontal,
		DirectionVertical,
	};
	
	inline std::string to_string(StylePsuedoTag tag)
	{
		switch (tag)
		{
			case StylePsuedoTag::UserArrangeable:
				return "userarrangeable";
			case StylePsuedoTag::DirectionHorizontal:
				return "direction-horizontal";
			case StylePsuedoTag::DirectionVertical:
				return "direction-vertical";
		}
	}
	
	template <size_t N = 1>
	class StylePsuedoTagSwitch;
	
	namespace detail
	{
		class StylePsuedoTagSwitchBase
		{
			template <size_t N>
			friend class Styling::StylePsuedoTagSwitch;
			
			private:
				Widgets::Widget *mWidget;
				
				StylePsuedoTagSwitchBase(Widgets::Widget *widget);
				
				unsigned long GetHasStylePsuedoTags(Utils::array_view<Styling::StylePsuedoTag> tags) const;
				void SetHasStylePsuedoTags(Utils::array_view<Styling::StylePsuedoTag> tags, unsigned long flags);
				void ReleaseStylePsuedoTagSwitches(Utils::array_view<Styling::StylePsuedoTag> tags);
		};
	}
	
	template <size_t N>
	class StylePsuedoTagSwitch :
		private detail::StylePsuedoTagSwitchBase
	{
		friend Widgets::Widget;
		
		public:
			StylePsuedoTagSwitch() = delete;
			StylePsuedoTagSwitch(const StylePsuedoTagSwitch &) = delete;
			~StylePsuedoTagSwitch();
			
			std::bitset<N> Get() const;
			void Set(std::bitset<N> flags);
		private:
			Widgets::Widget *mWidget;
			std::array<StylePsuedoTag, N> mTags;
			
			template <typename... Tags>
			StylePsuedoTagSwitch(Widgets::Widget *widget, Tags &&... tags);
	};
	
	template <>
	class StylePsuedoTagSwitch<1> :
		private detail::StylePsuedoTagSwitchBase
	{
		friend Widgets::Widget;
		
		public:
			StylePsuedoTagSwitch() = delete;
			StylePsuedoTagSwitch(const StylePsuedoTagSwitch &) = delete;
			~StylePsuedoTagSwitch();
			
			bool Get() const;
			void Set(bool flag);
		private:
			Widgets::Widget *mWidget;
			StylePsuedoTag mTag;
			
			StylePsuedoTagSwitch(Widgets::Widget *widget, StylePsuedoTag tag);
	};
	
	template <size_t N>
	template <typename... Tags>
	inline StylePsuedoTagSwitch<N>::StylePsuedoTagSwitch(Widgets::Widget *widget, Tags &&... tags) :
		StylePsuedoTagSwitchBase(widget),
		mTags({ std::forward<Tags>(tags)... })
	{
	}
	
	template <size_t N>
	StylePsuedoTagSwitch<N>::~StylePsuedoTagSwitch()
	{
		ReleaseStylePsuedoTagSwitches(mTags);
	}
	
	template <size_t N>
	std::bitset<N> StylePsuedoTagSwitch<N>::Get() const
	{
		return GetHasStylePsuedoTags(mTags);
	}
	
	template <size_t N>
	void StylePsuedoTagSwitch<N>::Set(std::bitset<N> flags)
	{
		SetHasStylePsuedoTags(mTags, flags.to_ulong());
	}
}

#endif
