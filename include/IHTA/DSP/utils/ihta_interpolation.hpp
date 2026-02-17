/**
 * \file ihta_interpolation.hpp
 * \brief Interpolation helper classes and functions for IHTA DSP library
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2025 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef INCLUDE_WATCHER_IHTA_DSP_UTILS_IHTA_INTERPOLATION_HPP
#define INCLUDE_WATCHER_IHTA_DSP_UTILS_IHTA_INTERPOLATION_HPP


#include <IHTA_DSP_export.h>
#include <algorithm>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace IHTA::DSP::utils
{

	template<typename T>
	class Interpolator1D
	{
		static_assert( std::is_floating_point_v<T>, "Interpolator1D requires a floating-point type" );

	public:
		enum class Method
		{
			PCHIP,
			CardinalSpline,
			CatmullRom,
			Linear
		};

		Interpolator1D( std::span<const T> x, std::span<const T> y, Method method = Method::PCHIP )
		    : m_x( x.begin( ), x.end( ) )
		    , m_y( y.begin( ), y.end( ) )
		    , m_method( method )
		{
			if( m_x.size( ) != m_y.size( ) || m_x.size( ) < 2 )
			{
				throw std::invalid_argument( "x and y must have same size >= 2" );
			}

			for( size_t i = 1; i < m_x.size( ); ++i )
			{
				if( m_x[i] <= m_x[i - 1] )
				{
					throw std::invalid_argument( "x must be strictly increasing" );
				}
			}

			if( m_method == Method::PCHIP )
			{
				compute_pchip_slopes( );
			}

			if( m_method == Method::CardinalSpline )
			{
				compute_cardinal_spline_slopes( T( 0.5 ) );
			}

			if( m_method == Method::CatmullRom )
			{
				compute_cardinal_spline_slopes( T( 0.0 ) );
			}
		}

		[[nodiscard]] T operator( )( T xq ) const noexcept { return interpolate( xq ); }

		[[nodiscard]] std::vector<T> operator( )( std::span<const T> xq ) const noexcept
		{
			std::vector<T> yq;
			yq.reserve( xq.size( ) );

			for( T xval: xq )
			{
				yq.push_back( interpolate( xval ) );
			}

			return yq;
		}

	private:
		std::vector<T> m_x, m_y, m_d;
		Method m_method;

		static constexpr int sign( T v ) { return ( v > T( 0 ) ) - ( v < T( 0 ) ); }

		void compute_pchip_slopes( ) noexcept
		{
			const size_t n = m_x.size( );
			m_d.resize( n );

			std::vector<T> h( n - 1 ), delta( n - 1 );

			for( size_t i = 0; i < n - 1; ++i )
			{
				h[i]     = m_x[i + 1] - m_x[i];
				delta[i] = ( m_y[i + 1] - m_y[i] ) / h[i];
			}

			// Edge case: only two points, use linear interpolation
			if( n == 2 )
			{
				m_d[0] = delta[0];
				m_d[1] = delta[0];
				return;
			}

			// Interior points
			for( size_t i = 1; i < n - 1; ++i )
			{
				int s0 = sign( delta[i - 1] );
				int s1 = sign( delta[i] );

				if( s0 != s1 || delta[i - 1] == T( 0 ) || delta[i] == T( 0 ) )
				{
					m_d[i] = T( 0 );
				}
				else
				{
					T w1   = T( 2 ) * h[i] + h[i - 1];
					T w2   = h[i] + T( 2 ) * h[i - 1];
					m_d[i] = T( 1 ) / ( ( w1 / delta[i - 1] + w2 / delta[i] ) / ( w1 + w2 ) );
				}
			}

			// Endpoint slopes (Fritsch-Carlson)
			m_d[0]     = compute_edge_case( h[0], h[1], delta[0], delta[1] );
			m_d[n - 1] = compute_edge_case( h[n - 2], h[n - 3], delta[n - 2], delta[n - 3] );
		}

		[[nodiscard]] T compute_edge_case( T h0, T h1, T m0, T m1 ) const noexcept
		{
			T d = ( ( T( 2 ) * h0 + h1 ) * m0 - h0 * m1 ) / ( h0 + h1 );

			// Check if d and m0 have different signs
			if( sign( d ) != sign( m0 ) )
			{
				return T( 0 );
			}

			// Check if m0 and m1 have different signs and |d| > 3*|m0|
			if( sign( m0 ) != sign( m1 ) && std::abs( d ) > T( 3 ) * std::abs( m0 ) )
			{
				return T( 3 ) * m0;
			}

			return d;
		}

		void compute_cardinal_spline_slopes( T tension ) noexcept
		{
			const size_t n = m_x.size( );
			m_d.resize( n );

			for( size_t i = 0; i < n; ++i )
			{
				if( i == 0 )
				{
					m_d[i] = ( T( 1 ) - tension ) * ( m_y[1] - m_y[0] ) / ( m_x[1] - m_x[0] );
				}
				else if( i == n - 1 )
				{
					m_d[i] = ( T( 1 ) - tension ) * ( m_y[n - 1] - m_y[n - 2] ) / ( m_x[n - 1] - m_x[n - 2] );
				}
				else
				{
					m_d[i] = ( T( 1 ) - tension ) * ( m_y[i + 1] - m_y[i - 1] ) / ( m_x[i + 1] - m_x[i - 1] );
				}
			}
		}

		T interpolate( T xq ) const
		{
			// Constant extrapolation
			if( xq <= m_x.front( ) )
			{
				return m_y.front( );
			}
			if( xq >= m_x.back( ) )
			{
				return m_y.back( );
			}

			auto it  = std::upper_bound( m_x.begin( ), m_x.end( ), xq );
			size_t i = size_t( it - m_x.begin( ) - 1 );

			T h = m_x[i + 1] - m_x[i];
			T t = ( xq - m_x[i] ) / h;

			if( m_method == Method::Linear )
			{
				return m_y[i] * ( T( 1 ) - t ) + m_y[i + 1] * t;
			}

			// Hermite basis
			T t2 = t * t;
			T t3 = t2 * t;

			T h00 = T( 2 ) * t3 - T( 3 ) * t2 + T( 1 );
			T h10 = t3 - T( 2 ) * t2 + t;
			T h01 = -T( 2 ) * t3 + T( 3 ) * t2;
			T h11 = t3 - t2;

			return h00 * m_y[i] + h10 * h * m_d[i] + h01 * m_y[i + 1] + h11 * h * m_d[i + 1];
		}
	};
} // namespace IHTA::DSP::utils

#endif // INCLUDE_WATCHER_IHTA_DSP_IHTA_DSP_FUNCTIONS_HPP