#ifndef Unicorn_Xr_Flow_ContentFlow_hpp
#define Unicorn_Xr_Flow_ContentFlow_hpp

#include "ContentLinearDirection.hpp"
#include "ContentOrientation.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The directions along which content (such as text) is placed.
	class ContentFlow
	{
		public:
			class scalar_proxy
			{
				friend class ContentFlow;

				public:
					constexpr operator double() const;
					constexpr scalar_proxy &operator =(double rhs);
				private:
					double mFactor;
					double &mReference;

					scalar_proxy() = delete;
					constexpr scalar_proxy(const scalar_proxy &) = default;
					constexpr scalar_proxy(scalar_proxy &&) = default;

					constexpr scalar_proxy(double factor, double &reference);
			};

			static constexpr scalar_proxy make_proxy(double factor, double &reference);
			static constexpr double make_proxy(double factor, double reference);

			static constexpr ContentLinearDirection TertiaryDirection = ContentLinearDirection::Decreasing;

			static const ContentFlow LtrTtb;			//!< Left-to-Right then Top-to-Bottom
			static const ContentFlow RtlTtb;			//!< Right-to-Left then Top-to-Bottom
			static const ContentFlow TtbLtr;			//!< Top-to-Bottom then Left-to-Right
			static const ContentFlow AutoHorizontal;	//!< Preferred Horizontal Flow based on Culture
			static const ContentFlow AutoVertical;		//!< Preferred Vertical Flow based on Culture
			static const ContentFlow Auto;				//!< Preferred Flow based on Culture

			static boost::qvm::vec<double, 3> GetTertiaryPhysicalVector();
			static boost::qvm::vec<double, 3> GetTertiaryPositivePhysicalVector();

			template <typename V>
			static auto Td(V &&v) -> decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0));

			template <typename V>
			static auto Ts(V &&v) -> decltype(X(std::forward<V>(v)));

			ContentOrientation Orientation;				//!< The orientation of lines of content (such as text).
			ContentLinearDirection PrimaryDirection;	//!< The direction that a line of content is placed.
			ContentLinearDirection SecondaryDirection;	//!< The direction that lines of content is placed.

			constexpr ContentFlow
			(
				ContentOrientation orientation,
				ContentLinearDirection primaryDirection,
				ContentLinearDirection secondaryDirection
			) :
				Orientation(orientation),
				PrimaryDirection(primaryDirection),
				SecondaryDirection(secondaryDirection)
			{
			}

			constexpr ContentLinearDirection GetHorizontalDirection() const
			{
				switch (Orientation)
				{
					case ContentOrientation::Horizontal:
						return PrimaryDirection;
					case ContentOrientation::Vertical:
						return SecondaryDirection;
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
						return SecondaryDirection;
					case ContentOrientation::Vertical:
						return PrimaryDirection;
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentFlow::GetHorizontalDirection expects a specific Orientation.");
				}

				throw std::invalid_argument("Invalid enum value.");
			}

			boost::qvm::vec<double, 3> GetPrimaryPhysicalVector() const;
			boost::qvm::vec<double, 3> GetSecondaryPhysicalVector() const;
			boost::qvm::vec<double, 3> GetPrimaryPositivePhysicalVector() const;
			boost::qvm::vec<double, 3> GetSecondaryPositivePhysicalVector() const;
			boost::qvm::vec<bool, 3> GetPrimaryPositivePhysicalVectorMask() const;
			boost::qvm::vec<bool, 3> GetSecondaryPositivePhysicalVectorMask() const;

			template <typename V>
			auto Pd(V &&v) const -> decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0));

			template <typename V>
			auto Sd(V &&v) const -> decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0));

			template <typename V>
			auto Ps(V &&v) const -> decltype(X(std::forward<V>(v)));

			template <typename V>
			auto Ss(V &&v) const -> decltype(X(std::forward<V>(v)));
	};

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

	inline constexpr ContentFlow::scalar_proxy::scalar_proxy(double factor, double &reference) :
		mFactor(factor), mReference(reference)
	{
	}

	inline constexpr ContentFlow::scalar_proxy::operator double() const
	{
		return mFactor * mReference;
	}

	inline constexpr ContentFlow::scalar_proxy &ContentFlow::scalar_proxy::operator =(double rhs)
	{
		mReference = rhs/mFactor;
		return *this;
	}

	inline constexpr ContentFlow::scalar_proxy ContentFlow::make_proxy(double factor, double &reference)
	{
		return scalar_proxy(factor, reference);
	}

	inline constexpr double ContentFlow::make_proxy(double factor, double reference)
	{
		return factor * reference;
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetTertiaryPhysicalVector()
	{
		return {0, 0, double(TertiaryDirection)};
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetTertiaryPositivePhysicalVector()
	{
		return {0, 0, 1};
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetPrimaryPhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {double(PrimaryDirection), 0, 0};
			case ContentOrientation::Vertical:
				return {0, double(PrimaryDirection), 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVector expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetSecondaryPhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {0, double(SecondaryDirection), 0};
			case ContentOrientation::Vertical:
				return {double(SecondaryDirection), 0, 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVector expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetPrimaryPositivePhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {1, 0, 0};
			case ContentOrientation::Vertical:
				return {0, 1, 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVector expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetSecondaryPositivePhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {0, 1, 0};
			case ContentOrientation::Vertical:
				return {1, 0, 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetSecondaryPositivePhysicalVector expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<bool, 3> ContentFlow::GetPrimaryPositivePhysicalVectorMask() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {true, false, false};
			case ContentOrientation::Vertical:
				return {false, true, false};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVectorMask expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<bool, 3> ContentFlow::GetSecondaryPositivePhysicalVectorMask() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {false, true, false};
			case ContentOrientation::Vertical:
				return {true, false, false};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetSecondaryPositivePhysicalVectorMask expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Pd(V &&v) const -> decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0))
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return make_proxy(double(PrimaryDirection), X(std::forward<V>(v)));
			case ContentOrientation::Vertical:
				return make_proxy(double(PrimaryDirection), Y(std::forward<V>(v)));
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::Pd expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Sd(V &&v) const -> decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0))
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return make_proxy(double(SecondaryDirection), Y(std::forward<V>(v)));
			case ContentOrientation::Vertical:
				return make_proxy(double(SecondaryDirection), X(std::forward<V>(v)));
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::Sd expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto ContentFlow::Ps(V &&v) const -> decltype(X(std::forward<V>(v)))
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
	inline auto ContentFlow::Ss(V &&v) const -> decltype(X(std::forward<V>(v)))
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
	inline auto ContentFlow::Td(V &&v) -> decltype(ContentFlow::make_proxy(X(std::forward<V>(v)), 1.0))
	{
		return make_proxy(double(TertiaryDirection), Z(std::forward<V>(v)));
	}

	template <typename V>
	inline auto ContentFlow::Ts(V &&v) -> decltype(X(std::forward<V>(v)))
	{
		return Z(std::forward<V>(v));
	}
}
}
}

#endif
