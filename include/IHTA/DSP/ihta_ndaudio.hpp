/**
 * \file ihta_ndaudio.hpp
 * \brief Class for handling N-dimensional audio data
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_HPP

#include <IHTA_DSP_export.h>
#include <array>
#include <memory>
#include <numeric>
#include <ranges>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>


namespace IHTA::DSP
{
	namespace detail
	{
		[[nodiscard]] constexpr inline std::vector<std::size_t> compute_strides( const std::vector<std::size_t>& shape )
		{
			std::vector<std::size_t> strides( shape.size( ) );
			if( shape.empty( ) )
			{
				return strides;
			}
			strides.back( ) = 1;
			for( std::size_t i = shape.size( ) - 1; i > 0; --i )
			{
				strides[i - 1] = strides[i] * shape[i];
			}
			return strides;
		}
	} // namespace detail


	template<typename T>
	class IHTANDAudioChannel
	{
	public:
		constexpr IHTANDAudioChannel( T* data, size_t n_samples ) : m_data( data ), m_n_samples( n_samples ) {}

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

	private:
		T* m_data;
		size_t m_n_samples;
	};

	template<typename T>
	class IHTANDAudioView
	{
	public:
		constexpr IHTANDAudioView( T* data, const std::vector<std::size_t>& shape )
		    : m_data( data )
		    , m_ndim( shape.size( ) )
		    , m_shape( shape )
		    , m_strides( detail::compute_strides( m_shape ) )
		{
		}

		constexpr IHTANDAudioView( T* data, std::vector<std::size_t> shape, std::vector<std::size_t> strides )
		    : m_data( data )
		    , m_ndim( shape.size( ) )
		    , m_shape( std::move( shape ) )
		    , m_strides( std::move( strides ) )
		{
		}

		[[nodiscard]] constexpr T* data( ) noexcept { return m_data; }
		[[nodiscard]] constexpr const T* data( ) const noexcept { return m_data; }
		[[nodiscard]] constexpr size_t data_size( ) const noexcept
		{
			return std::accumulate( m_shape.begin( ), m_shape.end( ), size_t( 1 ), std::multiplies<size_t>( ) );
		}
		[[nodiscard]] constexpr size_t n_samples( ) const noexcept { return m_shape.empty( ) ? 0 : m_shape.back( ); }
		[[nodiscard]] constexpr size_t n_channels( ) const noexcept
		{
			return m_shape.size( ) < 2 ? 1 : std::accumulate( m_shape.begin( ), m_shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
		}
		[[nodiscard]] constexpr const std::vector<size_t>& shape( ) const noexcept { return m_shape; }
		[[nodiscard]] constexpr const std::vector<size_t> channel_shape( ) const noexcept
		{
			return m_shape.size( ) < 2 ? std::vector<size_t>( ) : std::vector<size_t>( m_shape.begin( ), m_shape.end( ) - 1 );
		}
		[[nodiscard]] constexpr const std::vector<size_t>& strides( ) const noexcept { return m_strides; }

		[[nodiscard]] constexpr IHTANDAudioChannel<T> operator[]( std::initializer_list<std::size_t> channel_indices ) const { return channel_slice( channel_indices ); }

		[[nodiscard]] constexpr IHTANDAudioView<T> slice_dim( size_t dim, size_t index ) const
		{
			if( m_ndim < 2 )
			{
				throw std::runtime_error( "Cannot slice dimensions of 1D audio data." );
			}
			if( dim >= m_ndim - 1 )
			{
				throw std::out_of_range( "Dimension " + std::to_string( dim ) + " out of range for slicing. Last dimension is samples and cannot be sliced." );
			}
			if( index >= m_shape[dim] )
			{
				throw std::out_of_range( "Index " + std::to_string( index ) + " out of range for dimension " + std::to_string( dim ) + " with size " +
				                         std::to_string( m_shape[dim] ) + "." );
			}
			T* new_data = m_data + index * m_strides[dim];
			std::vector<std::size_t> new_shape;
			std::vector<std::size_t> new_strides;
			new_shape.reserve( m_ndim - 1 );
			new_strides.reserve( m_ndim - 1 );
			for( size_t i = 0; i < m_ndim; ++i )
			{
				if( i != dim )
				{
					new_shape.push_back( m_shape[i] );
					new_strides.push_back( m_strides[i] );
				}
			}
			return IHTANDAudioView<T>( new_data, std::move( new_shape ), std::move( new_strides ) );
		}

		[[nodiscard]] constexpr IHTANDAudioChannel<T> channel_slice( std::initializer_list<std::size_t> channel_indices ) const
		{
			const auto channel_shape = this->channel_shape( );
			if( channel_indices.size( ) > channel_shape.size( ) )
			{
				throw std::invalid_argument( "Too many indices for channel slicing." );
			}
			if( channel_indices.size( ) < channel_shape.size( ) )
			{
				throw std::invalid_argument( "Too few indices for channel slicing." );
			}

			if( m_shape.size( ) < 2 )
			{
				return IHTANDAudioChannel<T>( m_data, m_shape.empty( ) ? 0 : m_shape.back( ) );
			}

			auto channel_indices_it = channel_indices.begin( );
			auto channel_shape_it   = channel_shape.begin( );
			for( size_t idx = 0; channel_indices_it != channel_indices.end( ) && channel_shape_it != channel_shape.end( );
			     ++idx, ++channel_indices_it, ++channel_shape_it )
			{
				if( *channel_indices_it >= *channel_shape_it )
				{
					throw std::out_of_range( "Channel index " + std::to_string( *channel_indices_it ) + " out of range for dimension " + std::to_string( idx ) +
					                         " with size " + std::to_string( *channel_shape_it ) + "." );
				}
			}

			T* new_data = m_data + std::inner_product( channel_indices.begin( ), channel_indices.end( ), m_strides.begin( ), size_t( 0 ) );
			return IHTANDAudioChannel<T>( new_data, m_shape.back( ) );
		}

	private:
		T* m_data          = nullptr;
		std::size_t m_ndim = 0;
		std::vector<std::size_t> m_shape;
		std::vector<std::size_t> m_strides;
	};

	template<typename T>
	class IHTANDAudio
	{
	public:
		constexpr explicit IHTANDAudio( size_t n_samples, const std::vector<std::size_t>& channel_shape = { } )
		{
			m_shape.resize( channel_shape.size( ) + 1 );
			std::copy( channel_shape.begin( ), channel_shape.end( ), m_shape.begin( ) );
			m_shape.back( ) = n_samples;

			m_strides   = detail::compute_strides( m_shape );
			m_data_size = std::accumulate( m_shape.begin( ), m_shape.end( ), size_t( 1 ), std::multiplies<size_t>( ) );
			m_data      = std::make_unique<T[]>( m_data_size );
		}

		[[nodiscard]] constexpr T* data( ) noexcept { return m_data.get( ); }
		[[nodiscard]] constexpr const T* data( ) const noexcept { return m_data.get( ); }
		[[nodiscard]] constexpr size_t data_size( ) const noexcept { return m_data_size; }
		[[nodiscard]] constexpr size_t n_samples( ) const noexcept { return m_shape.empty( ) ? 0 : m_shape.back( ); }
		[[nodiscard]] constexpr size_t n_channels( ) const noexcept
		{
			return m_shape.size( ) < 2 ? 1 : std::accumulate( m_shape.begin( ), m_shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
		}
		[[nodiscard]] constexpr const std::vector<size_t>& shape( ) const noexcept { return m_shape; }
		[[nodiscard]] constexpr const std::vector<size_t> channel_shape( ) const noexcept
		{
			return m_shape.size( ) < 2 ? std::vector<size_t>( ) : std::vector<size_t>( m_shape.begin( ), m_shape.end( ) - 1 );
		}
		[[nodiscard]] constexpr const std::vector<size_t>& strides( ) const noexcept { return m_strides; }
		[[nodiscard]] constexpr IHTANDAudioView<T> slice_dim( size_t dim, size_t index ) const { return this->view( ).slice_dim( dim, index ); }

		[[nodiscard]] constexpr auto channel_slice( std::initializer_list<std::size_t> channel_indices ) const { return this->view( ).channel_slice( channel_indices ); }
		[[nodiscard]] constexpr IHTANDAudioChannel<T> operator[]( std::initializer_list<std::size_t> channel_indices ) const { return channel_slice( channel_indices ); }

		[[nodiscard]] constexpr IHTANDAudioView<T> view( ) noexcept { return IHTANDAudioView<T>( m_data.get( ), m_shape ); }
		[[nodiscard]] constexpr const IHTANDAudioView<T> view( ) const noexcept { return IHTANDAudioView<T>( m_data.get( ), m_shape ); }

	private:
		std::vector<std::size_t> m_shape;
		std::vector<std::size_t> m_strides;
		std::size_t m_data_size = 0;
		std::unique_ptr<T[]> m_data;
	};
} // namespace IHTA::DSP

#endif
