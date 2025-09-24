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

	template<typename Derived, typename T>
	class IHTANDAudioAccessorBase
	{
	public:
		using value_type = T;

		[[nodiscard]] constexpr T* data( ) noexcept { return self( ).data_impl( ); }
		[[nodiscard]] constexpr const T* data( ) const noexcept { return self( ).data_impl( ); }
		[[nodiscard]] constexpr size_t data_size( ) const noexcept { return self( ).data_size_impl( ); }
		[[nodiscard]] constexpr size_t n_samples( ) const noexcept { return self( ).n_samples_impl( ); }
		[[nodiscard]] constexpr size_t n_channels( ) const noexcept { return self( ).n_channels_impl( ); }

		[[nodiscard]] constexpr const std::span<size_t>& shape( ) const noexcept { return self( ).shape_impl( ); }
		[[nodiscard]] constexpr const std::span<size_t>& channel_shape( ) const noexcept { return self( ).channel_shape_impl( ); }
		[[nodiscard]] constexpr const std::span<size_t>& strides( ) const noexcept { return self( ).strides_impl( ); }

		[[nodiscard]] constexpr auto channel_slice( std::initializer_list<std::size_t> channel_indices ) const { return self( ).channel_slice_impl( channel_indices ); }

	private:
		[[nodiscard]] constexpr Derived& self( ) noexcept { return *static_cast<Derived*>( this ); }
		[[nodiscard]] constexpr const Derived& self( ) const noexcept { return *static_cast<const Derived*>( this ); }
	};

	// TODO: maybe add a AudioChannel class, then the view can be a sort if vector of AudioChannel objects when slicing the channels

	template<typename T>
	class IHTANDAudioView : public IHTANDAudioAccessorBase<IHTANDAudioView<T>, T>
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

	protected:
		[[nodiscard]] constexpr T* data_impl( ) noexcept { return m_data; }
		[[nodiscard]] constexpr const T* data_impl( ) const noexcept { return m_data; }
		[[nodiscard]] constexpr size_t data_size_impl( ) const noexcept
		{
			return std::accumulate( m_shape.begin( ), m_shape.end( ), size_t( 1 ), std::multiplies<size_t>( ) );
		}
		[[nodiscard]] constexpr size_t n_samples_impl( ) const noexcept { return m_shape.empty( ) ? 0 : m_shape.back( ); }
		[[nodiscard]] constexpr size_t n_channels_impl( ) const noexcept
		{
			return m_shape.size( ) < 2 ? 1 : std::accumulate( m_shape.begin( ), m_shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
		}
		[[nodiscard]] constexpr const std::span<size_t>& shape_impl( ) const noexcept { return m_shape; }
		[[nodiscard]] constexpr const std::span<size_t>& channel_shape_impl( ) const noexcept
		{
			return m_shape.size( ) < 2 ? std::span<size_t>( &m_shape[0], 1 ) : std::span<size_t>( m_shape.data( ), m_shape.size( ) - 1 );
		}
		[[nodiscard]] constexpr const std::span<size_t>& strides_impl( ) const noexcept { return m_strides; }

		[[nodiscard]] constexpr auto channel_slice_impl( std::initializer_list<std::size_t> channel_indices ) const
		{
			if( m_shape.size( ) < 2 )
			{
				throw std::runtime_error( "Cannot slice channels of 1D audio data." );
			}

			const auto channel_shape = this->channel_shape( );
			if( channel_indices.size( ) > channel_shape.size( ) )
			{
				throw std::invalid_argument( "Too many indices for channel slicing." );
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
			std::vector<std::size_t> new_shape( 1, m_shape.back( ) );
			std::vector<std::size_t> new_strides( 1, m_strides.back( ) );
			return IHTANDAudioView<T>( new_data, std::move( new_shape ), std::move( new_strides ) );
		}

	private:
		T* m_data          = nullptr;
		std::size_t m_ndim = 0;
		std::vector<std::size_t> m_shape;
		std::vector<std::size_t> m_strides;
	};

	template<typename T>
	class IHTANDAudio : public IHTANDAudioAccessorBase<IHTANDAudio<T>, T>
	{
	public:
		constexpr explicit IHTANDAudio( const std::vector<std::size_t>& shape )
		    : m_shape( shape )
		    , m_strides( detail::compute_strides( m_shape ) )
		    , m_data_size( std::accumulate( m_shape.begin( ), m_shape.end( ), size_t( 1 ), std::multiplies<size_t>( ) ) )
		    , m_data( std::make_unique<T[]>( m_data_size ) )
		{
		}

	protected:
		[[nodiscard]] constexpr T* data_impl( ) noexcept { return m_data.get( ); }
		[[nodiscard]] constexpr const T* data_impl( ) const noexcept { return m_data.get( ); }
		[[nodiscard]] constexpr size_t data_size_impl( ) const noexcept { return m_data_size; }
		[[nodiscard]] constexpr size_t n_samples_impl( ) const noexcept { return m_shape.empty( ) ? 0 : m_shape.back( ); }
		[[nodiscard]] constexpr size_t n_channels_impl( ) const noexcept
		{
			return m_shape.size( ) < 2 ? 1 : std::accumulate( m_shape.begin( ), m_shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
		}
		[[nodiscard]] constexpr const std::span<size_t>& shape_impl( ) const noexcept { return m_shape; }
		[[nodiscard]] constexpr const std::span<size_t>& channel_shape_impl( ) const noexcept
		{
			return m_shape.size( ) < 2 ? std::span<size_t>( &m_shape[0], 1 ) : std::span<size_t>( m_shape.data( ), m_shape.size( ) - 1 );
		}
		[[nodiscard]] constexpr const std::span<size_t>& strides_impl( ) const noexcept { return m_strides; }
		[[nodiscard]] constexpr auto channel_slice_impl( std::initializer_list<std::size_t> channel_indices ) const
		{
			return this->view( ).channel_slice_impl( channel_indices );
		}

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
