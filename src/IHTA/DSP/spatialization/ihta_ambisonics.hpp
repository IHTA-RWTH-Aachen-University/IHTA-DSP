/**
 * \file ihta_ambisonics.hpp
 * \brief Spatial encoding using Ambisonics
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_AMBISONICS_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_AMBISONICS_HPP

#include "IHTA/DSP/spatialization/ihta_spatialization.hpp"
#include "IHTA_DSP_export.h"
#include "ambi_enc.h"
#include "saf.h"

#include <algorithm>

#undef min

namespace IHTA::DSP
{
	class AmbisonicsSpatialization : public IHTASpatialization
	{
	public:
		enum class NormConvention
		{
			N3D,
			SN3D
		};

		explicit AmbisonicsSpatialization( size_t t_order, NormConvention t_norm_convention ) : m_order( t_order ), m_norm_convention( t_norm_convention )
		{
			m_input_channel_shape = { -1 }; // variable number of input channels

			// same as input channels, and order-dependent number of output channels
			m_output_channel_shape = { -1, static_cast<int>( ( m_order + 1 ) * ( m_order + 1 ) ) };
		}
		~AmbisonicsSpatialization( ) override = default;

		const std::vector<int> input_channel_shape( ) const override { return m_input_channel_shape; }
		const std::vector<int> output_channel_shape( ) const override { return m_output_channel_shape; }

		void set_orientations( const std::vector<Orientation>& t_orientations ) override
		{
			IHTASpatialization::set_orientations( t_orientations );

			m_Y_matrix.resize( ( m_order + 1 ) * ( m_order + 1 ) * t_orientations.size( ) );
			m_flat_orientations.resize( t_orientations.size( ) * 2 );

			for( size_t i = 0; i < t_orientations.size( ); ++i )
			{
				m_flat_orientations[2 * i]     = t_orientations[i].azimuth;
				m_flat_orientations[2 * i + 1] = t_orientations[i].elevation;
			}

			getRSH_recur( static_cast<int>( m_order ), m_flat_orientations.data( ), static_cast<int>( t_orientations.size( ) ), m_Y_matrix.data( ) );

			if( m_norm_convention == NormConvention::SN3D )
			{
				const auto N = ( m_order + 1 ) * ( m_order + 1 );
				for( size_t n = 0; n < N; ++n )
				{
					const auto order = static_cast<size_t>( std::sqrt( n ) );

					float factor = 1.0f / std::sqrt( 2.0f * order + 1.0f ); // N3D -> SN3D

					for( int p = 0; p < t_orientations.size( ); ++p )
					{
						m_Y_matrix[n * t_orientations.size( ) + p] *= factor;
					}
				}
			}
		}

		std::optional<std::string> validate_audio_context( const std::vector<size_t>& t_input_data_shape,
		                                                   const std::vector<size_t>& t_output_data_shape ) const noexcept override
		{
			if( t_input_data_shape.size( ) != 2 )
			{
				return "Input must be 1D (channels x samples).";
			}
			if( t_output_data_shape.size( ) != 3 )
			{
				return "Output must be 2D (channels x channels x samples).";
			}
			if( t_output_data_shape[1] != ( m_order + 1 ) * ( m_order + 1 ) )
			{
				return "Output must have " + std::to_string( ( m_order + 1 ) * ( m_order + 1 ) ) + " channels for the specified Ambisonics order.";
			}
			if( t_output_data_shape[0] != t_input_data_shape[0] )
			{
				return "Output dimension 0 must have the same number of channels as input.";
			}
			if( t_input_data_shape.back( ) != t_output_data_shape.back( ) )
			{
				return "Input and output must have the same number of samples.";
			}
			return std::nullopt;
		}

		void process_impl( const NdAudioView<float>& t_input, NdAudioView<float>& t_output ) override
		{
			const int nSH                      = static_cast<int>( ( m_order + 1 ) * ( m_order + 1 ) );
			const auto& Y_matrix               = m_Y_matrix;
			const auto& orientations           = get_orientations( );
			const auto num_channels_to_process = std::min( std::min( t_input.n_channels( ), t_output.channel_shape( ).front( ) ), orientations.size( ) );

			// TODO: check if this is memory layout efficient
			for( size_t ch = 0; ch < num_channels_to_process; ++ch )
			{
				const auto& input_channel = t_input[ch];
				auto output_slice = t_output.slice_dim( 0, ch );
				for( size_t n = 0; n < t_input.n_samples( ); ++n )
				{
					const auto& input_sample = input_channel[n];
					for( int sh = 0; sh < nSH; ++sh )
					{
						const auto& Y_value = Y_matrix[num_channels_to_process * sh + ch];
						output_slice[sh][n] = Y_value * input_sample;
					}
				}
			}
		}

		void prepare( float t_sample_rate, size_t t_samples_per_block ) override
		{
			m_sample_rate = t_sample_rate;
			m_block_size  = t_samples_per_block;
		}

	private:
		void* m_ambisonics_encoder;
		std::vector<int> m_input_channel_shape;
		std::vector<int> m_output_channel_shape;
		size_t m_order;
		float m_sample_rate = 0.0f;
		size_t m_block_size = 0;
		NormConvention m_norm_convention;

		///
		/// \brief Precomputed spherical harmonics matrix
		///
		/// Flat memory layout: [(order+1)^2 x num_directions]
		///
		std::vector<float> m_Y_matrix;
		std::vector<float> m_flat_orientations; ///< [num_directions x 2] (azimuth, elevation) in degree
	};
} // namespace IHTA::DSP

#endif