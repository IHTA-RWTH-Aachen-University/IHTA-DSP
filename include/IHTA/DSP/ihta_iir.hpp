/**
 * \file ihta_iir.hpp
 * \brief IIR filter implementation for digital signal processing.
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_IIR_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_IIR_HPP

#include "IHTA/DSP/ihta_biquad.hpp"

#include <IHTA_DSP_export.h>
#include <complex>
#include <numbers>
#include <span>

namespace IHTA::DSP
{
	/// \brief A general IIR filter based on a cascade of biquad sections.
	///
	/// This class implements a general IIR filter structure that can be configured with an arbitrary number of biquad sections.
	template<std::size_t NumSections>
	class IIRFilter
	{
	public:
		void setCoefficients( const std::span<const BiquadCoefficients, NumSections>& coeffs ) noexcept
		{
			for( size_t i = 0; i < NumSections; ++i )
			{
				m_sections[i].setCoefficients( coeffs[i] );
			}
		}

		void reset( ) noexcept
		{
			for( auto& section: m_sections )
			{
				section.reset( );
			}
		}

		void processBlock( std::span<float> audio_block ) noexcept
		{
			for( auto& section: m_sections )
			{
				section.processBlock( audio_block );
			}
		}

		std::complex<float> transferFunction( float frequency, float sample_rate ) const noexcept
		{
			std::complex<float> H_total( 1.0f, 0.0f );
			for( const auto& section: m_sections )
			{
				H_total *= section.transferFunction( frequency, sample_rate );
			}
			return H_total;
		}

	private:
		std::array<BiquadFilter, NumSections> m_sections = { };
	};
} // namespace IHTA::DSP

#endif // INCLUDE_WATCHER_IHTA_DSP_IHTA_IIR_HPP