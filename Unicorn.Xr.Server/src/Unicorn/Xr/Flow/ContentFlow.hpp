#ifndef Unicorn_Xr_Flow_ContentFlow_hpp
#define Unicorn_Xr_Flow_ContentFlow_hpp

#include "ContentAxis.hpp"
#include "ContentLinearDirection.hpp"
#include "ContentOrientation.hpp"

namespace Unicorn::Xr::Flow
{
	class ContentDirection;

	//! \brief The directions along which content (such as text) is placed.
	class ContentFlow
	{
		public:
			template <typename T>
			class scalar_proxy
			{
				friend class ContentFlow;

				public:
					constexpr operator T() const;
					constexpr scalar_proxy &operator =(T rhs);
				private:
					double mFactor;
					T &mReference;

					scalar_proxy() = delete;
					constexpr scalar_proxy(const scalar_proxy &) = default;
					constexpr scalar_proxy(scalar_proxy &&) = default;

					constexpr scalar_proxy(double factor, T &reference);
			};

			template <typename T>
			static constexpr scalar_proxy<T> make_proxy(double factor, T &reference);

			template <typename T>
			static constexpr T make_proxy(double factor, T reference);

			static constexpr ContentLinearDirection TertiaryLinearDirection = ContentLinearDirection::Decreasing;

			static const ContentFlow LtrTtb;			//!< Left-to-Right then Top-to-Bottom
			static const ContentFlow RtlTtb;			//!< Right-to-Left then Top-to-Bottom
			static const ContentFlow TtbLtr;			//!< Top-to-Bottom then Left-to-Right
			static const ContentFlow AutoHorizontal;	//!< Preferred Horizontal Flow based on Culture
			static const ContentFlow AutoVertical;		//!< Preferred Vertical Flow based on Culture
			static const ContentFlow Auto;				//!< Preferred Flow based on Culture

			static ContentDirection GetTertiaryPhysicalDirection();

			template <typename V>
			static auto Td(V &&v) -> decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0));

			template <typename V>
			static auto Ts(V &&v) -> decltype(X(std::forward<V>(v)));

			ContentOrientation Orientation;						//!< The orientation of lines of content (such as text).
			ContentLinearDirection PrimaryLinearDirection;		//!< The direction that a line of content is placed.
			ContentLinearDirection SecondaryLinearDirection;	//!< The direction that lines of content is placed.

			constexpr ContentFlow
			(
				ContentOrientation orientation,
				ContentLinearDirection primaryLinearDirection,
				ContentLinearDirection secondaryLinearDirection
			) :
				Orientation(orientation),
				PrimaryLinearDirection(primaryLinearDirection),
				SecondaryLinearDirection(secondaryLinearDirection)
			{
			}

			constexpr ContentLinearDirection GetHorizontalDirection() const
			{
				switch (Orientation)
				{
					case ContentOrientation::Horizontal:
						return PrimaryLinearDirection;
					case ContentOrientation::Vertical:
						return SecondaryLinearDirection;
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentFlow::GetHorizontalDirection expects a specific Orientation.");
				}

				throw std::invalid_argument("Invalid enum value.");
			}

			constexpr ContentLinearDirection GetVerticalDirection() const
			{
				switch (Orientation)
				{
					case ContentOrientation::Horizontal:
						return SecondaryLinearDirection;
					case ContentOrientation::Vertical:
						return PrimaryLinearDirection;
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentFlow::GetHorizontalDirection expects a specific Orientation.");
				}

				throw std::invalid_argument("Invalid enum value.");
			}

			ContentDirection GetPhysicalDirection(ContentAxis axis) const;
			ContentDirection GetPrimaryPhysicalDirection() const;
			ContentDirection GetSecondaryPhysicalDirection() const;

			template <typename T>
			boost::qvm::vec<T, 3> FromPhysicalToLogicalSizeVec(const boost::qvm::vec<T, 3> &physical) const;

			template <typename T>
			boost::qvm::vec<T, 3> FromLogicalToPhysicalSizeVec(const boost::qvm::vec<T, 3> &logical) const;

			template <typename V>
			auto Pd(V &&v) const -> decltype(ContentFlow::make_proxy(1.0, X(std::forward<V>(v))));

			template <typename V>
			auto Sd(V &&v) const -> decltype(ContentFlow::make_proxy(1.0, X(std::forward<V>(v))));

			template <typename V>
			auto Ps(V &&v) const -> decltype(X(std::forward<V>(v)));

			template <typename V>
			auto Ss(V &&v) const -> decltype(X(std::forward<V>(v)));
	};
}

#include "ContentDirection.hpp"

namespace Unicorn::Xr::Flow
{
	inline constexpr const ContentFlow ContentFlow::LtrTtb =
		ContentFlow
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Increasing,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentFlow ContentFlow::RtlTtb =
		ContentFlow
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Decreasing,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentFlow ContentFlow::TtbLtr =
		ContentFlow
		(
			ContentOrientation::Vertical,
			ContentLinearDirection::Decreasing,
			ContentLinearDirection::Increasing
		);

	inline constexpr const ContentFlow ContentFlow::AutoHorizontal =
		ContentFlow
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Auto,
			ContentLinearDirection::Auto
		);

	inline constexpr const ContentFlow ContentFlow::AutoVertical =
		ContentFlow
		(
			ContentOrientation::Vertical,
			ContentLinearDirection::Auto,
			ContentLinearDirection::Auto
		);

	inline constexpr const ContentFlow ContentFlow::Auto =
		ContentFlow
		(
			ContentOrientation::Auto,
			ContentLinearDirection::Auto,
			ContentLinearDirection::Auto
		);

	template <typename T>
	inline constexpr ContentFlow::scalar_proxy<T>::scalar_proxy(double factor, T &reference) :
		mFactor(factor), mReference(reference)
	{
	}

	template <typename T>
	inline constexpr ContentFlow::scalar_proxy<T>::operator T() const
	{
		return mFactor * mReference;
	}

	template <typename T>
	inline constexpr ContentFlow::scalar_proxy<T> &ContentFlow::scalar_proxy<T>::operator =(T rhs)
	{
		mReference = rhs/mFactor;
		return *this;
	}

	template <typename T>
	inline constexpr ContentFlow::scalar_proxy<T> ContentFlow::make_proxy(double factor, T &reference)
	{
		return scalar_proxy<T>(factor, reference);
	}

	template <typename T>
	inline constexpr T ContentFlow::make_proxy(double factor, T reference)
	{
		return factor * reference;
	}

	inline ContentDirection ContentFlow::GetTertiaryPhysicalDirection()
	{
		return ContentDirection(ContentAxis::Z, TertiaryLinearDirection);
	}

	inline ContentDirection ContentFlow::GetPhysicalDirection(ContentAxis axis) const
	{
		switch (axis)
		{
			case ContentAxis::LogicalPrimary:
				return GetPrimaryPhysicalDirection();
			case ContentAxis::LogicalSecondary:
				return GetSecondaryPhysicalDirection();
			case ContentAxis::LogicalTertiary:
				return GetTertiaryPhysicalDirection();
			case ContentAxis::X:
				return ContentDirection(ContentAxis::X, ContentLinearDirection::Increasing);
			case ContentAxis::Y:
				return ContentDirection(ContentAxis::Y, ContentLinearDirection::Increasing);
			case ContentAxis::Z:
				return ContentDirection(ContentAxis::Z, ContentLinearDirection::Increasing);
		}
	}

	inline ContentDirection ContentFlow::GetPrimaryPhysicalDirection() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return ContentDirection(ContentAxis::X, PrimaryLinearDirection);
			case ContentOrientation::Vertical:
				return ContentDirection(ContentAxis::Y, PrimaryLinearDirection);
			case ContentOrientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation to get physical Directions.");
		}
	}

	inline ContentDirection ContentFlow::GetSecondaryPhysicalDirection() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return ContentDirection(ContentAxis::Y, SecondaryLinearDirection);
			case ContentOrientation::Vertical:
				return ContentDirection(ContentAxis::X, SecondaryLinearDirection);
			case ContentOrientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation to get physical Directions.");
		}
	}

	template <typename T>
	inline boost::qvm::vec<T, 3> ContentFlow::FromPhysicalToLogicalSizeVec(const boost::qvm::vec<T, 3> &physical) const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return { Ps(physical), Ss(physical), Ts(physical) };
			case ContentOrientation::Vertical:
				return { Ss(physical), Ps(physical), Ts(physical) };
			case ContentOrientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation.");
		}
	}

	template <typename T>
	inline boost::qvm::vec<T, 3> ContentFlow::FromLogicalToPhysicalSizeVec(const boost::qvm::vec<T, 3> &logical) const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return { X(logical), Y(logical), Z(logical) };
			case ContentOrientation::Vertical:
				return { Y(logical), X(logical), Z(logical) };
			case ContentOrientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Pd(V &&v) const ->
		decltype(ContentFlow::make_proxy(1.0, X(std::forward<V>(v))))
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return make_proxy(double(PrimaryLinearDirection), X(std::forward<V>(v)));
			case ContentOrientation::Vertical:
				return make_proxy(double(PrimaryLinearDirection), Y(std::forward<V>(v)));
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::Pd expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Sd(V &&v) const ->
		decltype(ContentFlow::make_proxy(1.0, X(std::forward<V>(v))))
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return make_proxy(double(SecondaryLinearDirection), Y(std::forward<V>(v)));
			case ContentOrientation::Vertical:
				return make_proxy(double(SecondaryLinearDirection), X(std::forward<V>(v)));
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::Sd expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Ps(V &&v) const ->
		decltype(X(std::forward<V>(v)))
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return X(std::forward<V>(v));
			case ContentOrientation::Vertical:
				return Y(std::forward<V>(v));
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::Ps expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Ss(V &&v) const ->
		decltype(X(std::forward<V>(v)))
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return Y(std::forward<V>(v));
			case ContentOrientation::Vertical:
				return X(std::forward<V>(v));
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::Ss expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Td(V &&v) ->
		decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0))
	{
		return make_proxy(double(TertiaryLinearDirection), Z(std::forward<V>(v)));
	}

	template <typename V>
	inline auto ContentFlow::Ts(V &&v) ->
		decltype(X(std::forward<V>(v)))
	{
		return Z(std::forward<V>(v));
	}
}

#endif
