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

#include "IHTA/DSP/ihta_ndaudio_channel.hpp"
#include "IHTA/DSP/ihta_ndaudio_iterators.hpp"

#include <IHTA_DSP_export.h>
#include <algorithm>
#include <memory>
#include <numeric>
#include <ranges>
#include <stdexcept>
#include <string>
#include <valarray>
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
	class NdAudioView
	{
	public:
		constexpr NdAudioView( T* data, const std::vector<std::size_t>& shape, std::vector<std::size_t> strides = { } ) : m_shape( shape ), m_ndim( shape.size( ) )
		{
			if( strides.empty( ) )
			{
				strides = detail::compute_strides( m_shape );
				strides = { strides.begin( ), strides.end( ) - 1 };
				std::transform( strides.begin( ), strides.end( ), strides.begin( ),
				                [this]( auto t_stride ) { return t_stride / ( m_shape.empty( ) ? 1 : m_shape.back( ) ); } );
			}
			m_strides                = std::move( strides );
			const auto channel_count = m_shape.size( ) < 2 ? 1 : std::accumulate( m_shape.begin( ), m_shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
			m_channel_data_vec.resize( channel_count );
			for( size_t i = 0; i < channel_count; ++i )
			{
				m_channel_data_vec[i] = data + i * shape.back( );
			}
		}

		constexpr NdAudioView( const T* data, const std::vector<std::size_t>& shape, std::vector<std::size_t> strides = { } )
		    : NdAudioView( const_cast<T*>( data ), shape, std::move( strides ) )
		{
		}

		constexpr NdAudioView( std::vector<T*>&& data_vec, const std::vector<std::size_t>& shape, std::vector<std::size_t> strides = { } )
		    : m_shape( shape )
		    , m_ndim( shape.size( ) )
		    , m_channel_data_vec( std::move( data_vec ) )
		{
			if( strides.empty( ) )
			{
				strides = detail::compute_strides( m_shape );
				strides = { strides.begin( ), strides.end( ) - 1 };
				std::transform( strides.begin( ), strides.end( ), strides.begin( ),
				                [this]( auto t_stride ) { return t_stride / ( m_shape.empty( ) ? 1 : m_shape.back( ) ); } );
			}
			m_strides = std::move( strides );
			if( m_channel_data_vec.size( ) !=
			    ( m_shape.size( ) < 2 ? 1 : std::accumulate( m_shape.begin( ), m_shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) ) ) )
			{
				throw std::invalid_argument( "Data vector size does not match number of channels implied by shape." );
			}
		}

		constexpr NdAudioView( T** data, const std::vector<std::size_t>& shape )
		    : NdAudioView( std::vector<T*>(
		                       data, data + ( shape.size( ) < 2 ? 1 : std::accumulate( shape.begin( ), shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) ) ) ),
		                   shape )
		{
		}

		constexpr NdAudioView( const NdAudioChannel<T>& channel ) : NdAudioView( channel.data( ), std::vector<std::size_t> { 1, channel.n_samples( ) } ) {}

		// [[nodiscard]] constexpr const T** data( ) const noexcept { return m_channel_data_vec.data( ); }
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

		[[nodiscard]] constexpr NdAudioChannel<T> operator[]( std::initializer_list<std::size_t> channel_indices ) const { return channel_slice( channel_indices ); }

		[[nodiscard]] constexpr NdAudioChannel<T> operator[]( size_t channel_index ) const
		{
			if( channel_index >= n_channels( ) )
			{
				throw std::out_of_range( "Channel index " + std::to_string( channel_index ) + " out of range for audio with " + std::to_string( n_channels( ) ) +
				                         " channels." );
			}
			return NdAudioChannel<T>( m_channel_data_vec[channel_index], n_samples( ) );
		}

		[[nodiscard]] constexpr NdAudioChannel<T> operator[]( std::vector<std::size_t> channel_indices ) const { return channel_slice( channel_indices ); }

		[[nodiscard]] constexpr NdAudioView<T> slice_dim( size_t dim, size_t index ) const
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
			std::vector<T*> new_data;
			std::vector<std::size_t> new_shape;
			new_shape.reserve( m_shape.size( ) - 1 );
			new_data.resize( n_channels( ) / m_shape[dim] );
			for( size_t d = 0; d < m_shape.size( ); ++d )
			{
				if( d != dim )
				{
					new_shape.push_back( m_shape[d] );
				}
			}
			// channel pointer memory layout for 2D array: |0, 0|0, 1|0, shape[1]-1|1, 0|1, 1|...|shape[0]-1, shape[1]-1|
			for( size_t ch = 0, idx = 0; ch < n_channels( ); ++ch )
			{
				size_t coord = ( ch / m_strides[dim] ) % m_shape[dim];
				if( coord == index )
				{
					new_data[idx++] = m_channel_data_vec[ch];
				}
			}

			return NdAudioView<T>( std::move( new_data ), std::move( new_shape ) );
		}

		[[nodiscard]] constexpr NdAudioChannel<T> channel_slice( std::initializer_list<std::size_t> channel_indices ) const
		{
			return channel_slice( std::vector<std::size_t>( channel_indices ) );
		}

		[[nodiscard]] constexpr NdAudioChannel<T> channel_slice( std::vector<std::size_t> channel_indices ) const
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
				return NdAudioChannel<T>( m_channel_data_vec[0], m_shape.empty( ) ? 0 : m_shape.back( ) );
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

			const auto flattened_channel_index = std::inner_product( channel_indices.begin( ), channel_indices.end( ), m_strides.begin( ), size_t( 0 ) );
			return NdAudioChannel<T>( m_channel_data_vec[flattened_channel_index], m_shape.back( ) );
		}

		NonContChannelIterator<T> begin( ) { return NonContChannelIterator<T>( m_channel_data_vec, 0, m_shape ); }
		NonContChannelIterator<T> end( ) { return NonContChannelIterator<T>( m_channel_data_vec, n_channels( ), m_shape ); }
		ConstNonContChannelIterator<T> begin( ) const { return ConstNonContChannelIterator<T>( m_channel_data_vec, 0, m_shape ); }
		ConstNonContChannelIterator<T> end( ) const { return ConstNonContChannelIterator<T>( m_channel_data_vec, n_channels( ), m_shape ); }
		ConstNonContChannelIterator<T> cbegin( ) const { return ConstNonContChannelIterator<T>( m_channel_data_vec, 0, m_shape ); }
		ConstNonContChannelIterator<T> cend( ) const { return ConstNonContChannelIterator<T>( m_channel_data_vec, n_channels( ), m_shape ); }

		[[nodiscard]] std::unique_ptr<T*[]> to_carray( ) const noexcept
		{
			const size_t n_channels = m_shape.size( ) < 2 ? 1 : this->n_channels( );
			auto channel_ptrs       = std::make_unique<T*[]>( n_channels );
			for( size_t ch = 0; ch < n_channels; ++ch )
			{
				channel_ptrs[ch] = m_channel_data_vec[ch];
			}
			return channel_ptrs; // RVO
		}

	private:
		std::vector<T*> m_channel_data_vec;
		std::vector<std::size_t> m_shape;
		std::vector<std::size_t> m_strides;
		std::size_t m_ndim = 0;
	};

	template<typename T>
	class NdAudio
	{
	public:
		constexpr NdAudio( ) = default;

		constexpr explicit NdAudio( size_t n_samples, const std::vector<std::size_t>& channel_shape = { } )
		{
			m_shape.resize( channel_shape.size( ) + 1 );
			std::copy( channel_shape.begin( ), channel_shape.end( ), m_shape.begin( ) );
			m_shape.back( ) = n_samples;

			m_strides   = detail::compute_strides( m_shape );
			m_data_size = std::accumulate( m_shape.begin( ), m_shape.end( ), size_t( 1 ), std::multiplies<size_t>( ) );
			m_data      = std::make_unique<T[]>( m_data_size );
		}

		constexpr NdAudio( const NdAudioView<T>& view )
		{
			m_shape     = view.shape( );
			m_strides   = detail::compute_strides( m_shape );
			m_data_size = std::accumulate( m_shape.begin( ), m_shape.end( ), size_t( 1 ), std::multiplies<size_t>( ) );
			m_data      = std::make_unique<T[]>( m_data_size );
			for( size_t ch = 0; ch < n_channels( ); ++ch )
			{
				std::copy( view[ch].begin( ), view[ch].end( ), m_data.get( ) + ch * n_samples( ) );
			}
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
		[[nodiscard]] constexpr NdAudioView<T> slice_dim( size_t dim, size_t index ) const { return this->view( ).slice_dim( dim, index ); }

		[[nodiscard]] constexpr auto channel_slice( std::initializer_list<std::size_t> channel_indices ) const { return this->view( ).channel_slice( channel_indices ); }
		[[nodiscard]] constexpr NdAudioChannel<T> operator[]( std::initializer_list<std::size_t> channel_indices ) const { return channel_slice( channel_indices ); }
		[[nodiscard]] constexpr NdAudioChannel<T> operator[]( size_t channel_index ) const { return this->view( )[channel_index]; }

		[[nodiscard]] constexpr NdAudioView<T> view( ) noexcept { return NdAudioView<T>( m_data.get( ), m_shape ); }
		[[nodiscard]] constexpr const NdAudioView<T> view( ) const noexcept { return NdAudioView<T>( m_data.get( ), m_shape ); }

		ChannelIterator<T> begin( ) { return ChannelIterator<T>( data( ), 0, m_shape, m_strides ); }
		ChannelIterator<T> end( ) { return ChannelIterator<T>( data( ), n_channels( ), m_shape, m_strides ); }
		ConstChannelIterator<T> begin( ) const { return ConstChannelIterator<T>( data( ), 0, m_shape, m_strides ); }
		ConstChannelIterator<T> end( ) const { return ConstChannelIterator<T>( data( ), n_channels( ), m_shape, m_strides ); }
		ConstChannelIterator<T> cbegin( ) const { return ConstChannelIterator<T>( data( ), 0, m_shape, m_strides ); }
		ConstChannelIterator<T> cend( ) const { return ConstChannelIterator<T>( data( ), n_channels( ), m_shape, m_strides ); }

		[[nodiscard]] std::unique_ptr<T*[]> to_carray( ) const noexcept
		{
			const size_t n_channels = m_shape.size( ) < 2 ? 1 : this->n_channels( );
			auto channel_ptrs       = std::make_unique<T*[]>( n_channels );
			for( size_t ch = 0; ch < n_channels; ++ch )
			{
				channel_ptrs[ch] = m_data.get( ) + ch * m_shape.back( );
			}
			return channel_ptrs; // RVO
		}

	private:
		std::vector<std::size_t> m_shape;
		std::vector<std::size_t> m_strides;
		std::size_t m_data_size     = 0;
		std::unique_ptr<T[]> m_data = nullptr;
	};

	template<typename T>
	NdAudioView<T> make_ndaudio_view( std::vector<std::vector<T>>& channel_data )
	{
		std::vector<T*> channel_ptrs( channel_data.size( ) );
		std::transform( channel_data.begin( ), channel_data.end( ), channel_ptrs.begin( ), []( auto& vec ) { return vec.data( ); } );
		return NdAudioView<T>( std::move( channel_ptrs ), std::vector<std::size_t> { channel_data.size( ), channel_data.empty( ) ? 0 : channel_data[0].size( ) } );
	}

	template<typename T>
	NdAudioView<T> make_ndaudio_view( std::vector<std::valarray<T>>& channel_data )
	{
		std::vector<T*> channel_ptrs( channel_data.size( ) );
		std::transform( channel_data.begin( ), channel_data.end( ), channel_ptrs.begin( ), []( auto& channel ) { return &channel[0]; } );
		return NdAudioView<T>( std::move( channel_ptrs ), std::vector<std::size_t> { channel_data.size( ), channel_data.empty( ) ? 0 : channel_data[0].size( ) } );
	}

	template<typename T>
	const NdAudioView<T> make_ndaudio_view( const std::vector<std::vector<T>>& channel_data )
	{
		std::vector<T*> channel_ptrs( channel_data.size( ) );
		std::transform( channel_data.begin( ), channel_data.end( ), channel_ptrs.begin( ), []( auto& vec ) { return const_cast<T*>( vec.data( ) ); } );
		return NdAudioView<T>( std::move( channel_ptrs ), std::vector<std::size_t> { channel_data.size( ), channel_data.empty( ) ? 0 : channel_data[0].size( ) } );
	}

	template<typename T>
	const NdAudioView<T> make_ndaudio_view( const std::vector<std::valarray<T>>& channel_data )
	{
		std::vector<T*> channel_ptrs( channel_data.size( ) );
		std::transform( channel_data.begin( ), channel_data.end( ), channel_ptrs.begin( ), []( auto& channel ) { return const_cast<T*>( &channel[0] ); } );
		return NdAudioView<T>( std::move( channel_ptrs ), std::vector<std::size_t> { channel_data.size( ), channel_data.empty( ) ? 0 : channel_data[0].size( ) } );
	}
} // namespace IHTA::DSP

#endif
