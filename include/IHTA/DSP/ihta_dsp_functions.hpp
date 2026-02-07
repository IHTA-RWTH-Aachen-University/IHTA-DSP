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


#include <IHTA/DSP/ihta_ndaudio.hpp>
#include <IHTA/DSP/ihta_ndaudio_channel.hpp>
#include <IHTA_DSP_export.h>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <valarray>
#include <complex>

namespace IHTA::DSP
{
	//! @brief Computes the minimum-phase complex frequency spectrum from a given magnitude spectrum.
	//! @details Reconstructs the minimum-phase complex frequency spectrum using cepstral analysis and
	//!          a symmetric weighting window to enforce minimum-phase characteristics. The process involves:
	//!          1. Adjusting the input magnitude spectrum to ensure strictly positive values for stability.
	//!          2. Computing the logarithm of the adjusted magnitude spectrum.
	//!          3. Performing an inverse real Fourier transform (IFFT) to obtain the real cepstrum.
	//!          4. Applying a symmetric weighting window to retain minimum-phase components in the cepstrum.
	//!          5. Transforming the modified cepstrum back to the frequency domain using the Fourier transform.
	//!          6. Constructing the minimum-phase complex spectrum by exponentiating the result and rescaling.
	//! @param mag_spectrum Input magnitude spectrum as a `std::valarray<float>`, assumed to contain non-negative values.
	//! @return Minimum-phase complex frequency spectrum as a `std::valarray<std::complex<float>>`.
	//! @note A small numerical offset is added to the input to avoid instability during logarithmic calculations.
	//!       Symmetry in the cepstral domain ensures minimum-phase characteristics in the frequency domain.
	IHTA_DSP_EXPORT std::valarray<std::complex<float>> compute_minimum_phase( const std::valarray<float>& mag_spectrum );


} // namespace IHTA::DSP

#endif // INCLUDE_WATCHER_IHTA_DSP_IHTA_DSP_FUNCTIONS_HPP