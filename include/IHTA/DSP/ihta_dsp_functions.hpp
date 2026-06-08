/**
 * \file ihta_dsp_functions.hpp
 * \brief Functions for signal processing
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_DSP_FUNCTIONS_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_DSP_FUNCTIONS_HPP


#include "IHTA/DSP/utils/ihta_interpolation.hpp"

#include <IHTA_DSP_export.h>
#include <complex>
#include <iterator>
#include <numbers>
#include <numeric>
#include <span>
#include <stdexcept>
#include <valarray>

namespace IHTA::DSP
{
	//! \brief Computes the minimum-phase complex frequency spectrum from a given magnitude spectrum.
	//! \details Reconstructs the minimum-phase complex frequency spectrum using cepstral analysis and
	//!          a symmetric weighting window to enforce minimum-phase characteristics. The process involves:
	//!          1. Adjusting the input magnitude spectrum to ensure strictly positive values for stability.
	//!          2. Computing the logarithm of the adjusted magnitude spectrum.
	//!          3. Performing an inverse real Fourier transform (IFFT) to obtain the real cepstrum.
	//!          4. Applying a symmetric weighting window to retain minimum-phase components in the cepstrum.
	//!          5. Transforming the modified cepstrum back to the frequency domain using the Fourier transform.
	//!          6. Constructing the minimum-phase complex spectrum by exponentiating the result and rescaling.
	//! \param mag_spectrum Input magnitude spectrum as a `std::valarray<float>`, assumed to contain non-negative values.
	//! \return Minimum-phase complex frequency spectrum as a `std::valarray<std::complex<float>>`.
	//! \note A small numerical offset is added to the input to avoid instability during logarithmic calculations.
	//!       Symmetry in the cepstral domain ensures minimum-phase characteristics in the frequency domain.
	[[nodiscard]] IHTA_DSP_EXPORT std::valarray<std::complex<float>> compute_minimum_phase( std::span<const float> mag_spectrum );

	inline [[nodiscard]] std::valarray<std::complex<float>> compute_minimum_phase( std::span<const std::complex<float>> mag_spectrum )
	{
		std::valarray<float> mag_only( mag_spectrum.size( ) );
		for( size_t i = 0; i < mag_spectrum.size( ); ++i )
		{
			mag_only[i] = std::abs( mag_spectrum[i] );
		}
		return compute_minimum_phase( mag_only );
	}

	/// \brief Interpolates a spectrum using magnitude and phase spline interpolation.
	/// \param y_values The complex values of the spectrum to be interpolated.
	/// \param x_values The corresponding frequencies for the input spectrum values.
	/// \param x_new The frequencies at which to evaluate the interpolated spectrum.
	/// \param extrapolate_before_interpolation If true, the input spectrum will be extrapolated before interpolation to cover the range of x_new.
	/// \return A valarray of complex values representing the interpolated spectrum at the frequencies specified in x_new.
	[[nodiscard]] IHTA_DSP_EXPORT std::valarray<std::complex<float>> interpolate_spectrum(
	    std::span<const std::complex<float>> y_values, std::span<const float> x_values, std::span<const float> x_new,
	    IHTA::DSP::utils::Interpolator1D<float>::Method method = IHTA::DSP::utils::Interpolator1D<float>::Method::PCHIP );

	//! @brief Matlab `Linspace( begin, end, number of points )`.
	//! @param begin Beginning of vector inverval.
	//! @param end End of vector interval.
	//! @param steps Number of points.
	//! @return valarray of complex numbers, vector of evenly spaced real numbers between 'begin' and 'end'.
	template<typename T>
	[[nodiscard]] std::valarray<T> linspace( T begin, T end, int steps ) noexcept
	{
		std::valarray<T> vec( steps );
		const auto delta = ( end - begin ) / T( steps - 1 );
		std::generate( std::begin( vec ), std::end( vec ), [begin, delta, n = T( 0.0 )]( ) mutable { return begin + delta * n++; } );

		return vec;
	}

	//! \brief Computes the argument (phase) of a complex array, with optional phase unwrapping.
	//! \param complex_array Input array of complex numbers.
	//! \param unwrap If true, the function will perform phase unwrapping to remove discontinuities greater than PI.
	//! \return A valarray of floats representing the phase angles of the input complex numbers, optionally unwrapped.
	inline [[nodiscard]] std::valarray<float> arg( std::span<const std::complex<float>> complex_array, bool unwrap = false ) noexcept
	{
		std::valarray<float> angles( complex_array.size( ) );
		for( size_t i = 0; i < complex_array.size( ); ++i )
		{
			angles[i] = std::arg( complex_array[i] );
		}

		if( unwrap )
		{
			size_t m = angles.size( );

			std::valarray<float> delta( m - 1 );
			for( size_t i = 0; i < m - 1; ++i )
			{
				delta[i] = angles[i + 1] - angles[i];
			}

			delta = delta / ( 2 * std::numbers::pi_v<float> );

			for( size_t i = 0; i < delta.size( ); ++i )
			{
				if( std::abs( delta[i] - std::floor( delta[i] ) ) <= 0.5 )
				{
					delta[i] = std::floor( delta[i] );
				}
				else
				{
					delta[i] = std::round( delta[i] );
				}
			}

			std::valarray<float> cumulative_corr( delta );
			for( size_t i = 1; i < delta.size( ); ++i )
			{
				cumulative_corr[i] += cumulative_corr[i - 1];
			}

			for( size_t i = 1; i < m; ++i )
			{
				angles[i] -= (2 * std::numbers::pi_v<float>)*cumulative_corr[i - 1];
			}
		}

		return angles;
	}

} // namespace IHTA::DSP

#endif // INCLUDE_WATCHER_IHTA_DSP_IHTA_DSP_FUNCTIONS_HPP