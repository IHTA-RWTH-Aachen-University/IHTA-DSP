/**
 * \file ihta_biquad.hpp
 * \brief Biquad filter implementation for digital signal processing.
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_BIQUAD_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_BIQUAD_HPP

#include <IHTA_DSP_export.h>
#include <complex>
#include <numbers>
#include <span>

namespace IHTA::DSP
{
	///
	/// \brief Second-order IIR biquad filter coefficients
	///
	struct BiquadCoefficients
	{
		float b0 = 0.0f, b1 = 0.0f, b2 = 0.0f; // Feedforward coefficients
		float a1 = 0.0f, a2 = 0.0f;            // Feedback coefficients (a0 is assumed to be 1)
	};

	///
	/// \brief Second-order IIR biquad filter implementation.
	///
	class BiquadFilter
	{
	public:
		///
		/// \brief Set the Coefficients for the biquad filter.
		///
		/// \param coeffs The biquad coefficients.
		///
		void setCoefficients( const BiquadCoefficients& coeffs ) noexcept { m_coefficients = coeffs; }

		/// \brief Reset the internal state of the biquad filter.
		void reset( ) noexcept { m_x1 = m_x2 = 0.0f; }

		///
		/// \brief Process a block of audio samples through the biquad filter.
		///
		/// The samples in the audio block are processed in-place, meaning the input samples will be overwritten with the output samples.
		/// \param audio_block The audio block to process.
		///
		void processBlock( std::span<float> audio_block ) noexcept
		{
			const auto local_b0 = m_coefficients.b0;
			const auto local_b1 = m_coefficients.b1;
			const auto local_b2 = m_coefficients.b2;
			const auto local_a1 = m_coefficients.a1;
			const auto local_a2 = m_coefficients.a2;

			auto local_x1 = m_x1;
			auto local_x2 = m_x2;

			for( auto& sample: audio_block )
			{
				// TDF-II Biquad: y[n] = b0*x[n] + x1
				float y0 = local_b0 * sample + local_x1;

				// Update delay line
				local_x1 = local_b1 * sample - local_a1 * y0 + local_x2;
				local_x2 = local_b2 * sample - local_a2 * y0;

				// Output
				sample = y0;
			}

			// Update member variables (thread-safe atomic update)
			m_x1 = local_x1;
			m_x2 = local_x2;
		}

		///
		/// \brief Compute the transfer function value of the biquad filter at a given frequency and sample rate.
		/// \param frequency The frequency at which to evaluate the transfer function (in Hz).
		/// \param sample_rate The sample rate of the system (in Hz).
		/// \return The complex value of the transfer function at the specified frequency.
		///
		std::complex<float> transferFunction( float frequency, float sample_rate ) const noexcept
		{
			const float omega                     = 2.0f * std::numbers::pi_v<float> * frequency / sample_rate;
			const std::complex<float> z           = std::polar( 1.0f, -omega ); // z^-1
			const std::complex<float> numerator   = m_coefficients.b0 + m_coefficients.b1 * z + m_coefficients.b2 * z * z;
			const std::complex<float> denominator = 1.0f + m_coefficients.a1 * z + m_coefficients.a2 * z * z;
			return numerator / denominator;
		}

	private:
		BiquadCoefficients m_coefficients { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }; ///< Internal storage for the biquad coefficients
		float m_x1 { 0.0f }, m_x2 { 0.0f };                                 ///< Internal state variables for the biquad filter (delay line)
	};
} // namespace IHTA::DSP

#endif // INCLUDE_WATCHER_IHTA_DSP_IHTA_BIQUAD_HPP