/**
 * \file ihta_ndaudio_channel.hpp
 * \brief Class for handling single audio channel in N-dimensional audio data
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_CHANNEL_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_CHANNEL_HPP

#include <IHTA_DSP_export.h>
#include <stdexcept>
#include <string>

namespace IHTA::DSP
{
	template<typename T>
	class NdAudioChannel
	{
	public:
		constexpr NdAudioChannel( T* data, size_t n_samples ) : m_data( data ), m_n_samples( n_samples ) {}

		[[nodiscard]] constexpr T* data( ) noexcept { return m_data; }
		[[nodiscard]] constexpr const T* data( ) const noexcept { return m_data; }
		[[nodiscard]] constexpr size_t n_samples( ) const noexcept { return m_n_samples; }
		[[nodiscard]] constexpr T& operator[]( size_t sample_index )
		{
			if( sample_index >= m_n_samples )
			{
				throw std::out_of_range( "Sample index " + std::to_string( sample_index ) + " out of range for channel with " + std::to_string( m_n_samples ) +
				                         " samples." );
			}
			return m_data[sample_index];
		}
		[[nodiscard]] constexpr const T& operator[]( size_t sample_index ) const
		{
			if( sample_index >= m_n_samples )
			{
				throw std::out_of_range( "Sample index " + std::to_string( sample_index ) + " out of range for channel with " + std::to_string( m_n_samples ) +
				                         " samples." );
			}
			return m_data[sample_index];
		}

		[[nodiscard]] constexpr T* begin( ) noexcept { return m_data; }
		[[nodiscard]] constexpr T* end( ) noexcept { return m_data + m_n_samples; }
		[[nodiscard]] constexpr const T* begin( ) const noexcept { return m_data; }
		[[nodiscard]] constexpr const T* end( ) const noexcept { return m_data + m_n_samples; }
		[[nodiscard]] constexpr const T* cbegin( ) const noexcept { return m_data; }
		[[nodiscard]] constexpr const T* cend( ) const noexcept { return m_data + m_n_samples; }

		constexpr NdAudioChannel<T> operator+=( const NdAudioChannel<T>& other )
		{
			if( m_n_samples != other.n_samples( ) )
			{
				throw std::invalid_argument( "Channels must have the same number of samples for addition." );
			}

			for( size_t n = 0; n < m_n_samples; ++n )
			{
				m_data[n] += other[n];
			}
			return *this;
		}

		constexpr NdAudioChannel<T> operator-=( const NdAudioChannel<T>& other )
		{
			if( m_n_samples != other.n_samples( ) )
			{
				throw std::invalid_argument( "Channels must have the same number of samples for subtraction." );
			}

			for( size_t n = 0; n < m_n_samples; ++n )
			{
				m_data[n] -= other[n];
			}
			return *this;
		}

	private:
		T* m_data;
		size_t m_n_samples;
	};
} // namespace IHTA::DSP

#endif