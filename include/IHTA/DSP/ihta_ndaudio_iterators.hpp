/**
 * \file ihta_ndaudio_iterators.hpp
 * \brief Iterator classes for IHTANDAudio and IHTANDAudioView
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_ITERATORS_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_ITERATORS_HPP

#include "IHTA/DSP/ihta_ndaudio_channel.hpp"

#include <IHTA/DSP/ihta_ndaudio.hpp>
#include <IHTA_DSP_export.h>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace IHTA::DSP
{
	template<typename T>
	class ChannelIterator
	{
	public:
		using iterator_category = std::random_access_iterator_tag;
		using value_type        = IHTANDAudioChannel<T>;
		using difference_type   = std::ptrdiff_t;
		using reference         = value_type&;
		using pointer           = value_type*;

		ChannelIterator( ) : m_data( nullptr ), m_index( 0 ), m_shape( nullptr ), m_strides( nullptr ), m_current( nullptr, 0 ) {}

		ChannelIterator( T* data, size_t index, const std::vector<size_t>& shape, const std::vector<size_t>& strides )
		    : m_data( data )
		    , m_index( index )
		    , m_shape( &shape )
		    , m_strides( &strides )
		    , m_current( nullptr, 0 )
		{
			m_channels_total = shape.empty( ) ? 0 : std::accumulate( shape.begin( ), shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
			m_n_samples      = shape.empty( ) ? 0 : shape.back( );
		}

		reference operator*( ) const
		{
			// compute offset into data for this channel
			size_t offset = 0;
			size_t idx    = m_index;
			// Iterate over dimensions in reverse (last dimension first, except the sample dimension)
			for( size_t rev_dim = m_shape->size( ) - 2 + 1; rev_dim-- > 0; )
			{
				size_t dim_size = ( *m_shape )[rev_dim];
				size_t coord    = idx % dim_size;
				idx /= dim_size;
				offset += coord * ( *m_strides )[rev_dim];
			}
			m_current = value_type( m_data + offset, m_n_samples );
			return m_current; // reference so auto& works
		}

		ChannelIterator& operator++( )
		{
			++m_index;
			return *this;
		}
		ChannelIterator operator++( int )
		{
			auto tmp = *this;
			++( *this );
			return tmp;
		}
		ChannelIterator& operator--( )
		{
			--m_index;
			return *this;
		}
		ChannelIterator operator--( int )
		{
			auto tmp = *this;
			--( *this );
			return tmp;
		}

		ChannelIterator& operator+=( difference_type n )
		{
			m_index += n;
			return *this;
		}
		ChannelIterator& operator-=( difference_type n )
		{
			m_index -= n;
			return *this;
		}

		reference operator[]( difference_type n ) const
		{
			ChannelIterator tmp = *this;
			tmp += n;
			return *tmp;
		}

		friend ChannelIterator operator+( ChannelIterator it, difference_type n ) { return it += n; }
		friend ChannelIterator operator-( ChannelIterator it, difference_type n ) { return it -= n; }
		friend difference_type operator-( const ChannelIterator& a, const ChannelIterator& b ) { return a.m_index - b.m_index; }
		friend ChannelIterator operator+( difference_type n, ChannelIterator it ) { return it += n; }

		friend bool operator==( const ChannelIterator& a, const ChannelIterator& b ) { return a.m_index == b.m_index; }
		friend bool operator!=( const ChannelIterator& a, const ChannelIterator& b ) { return !( a == b ); }
		friend bool operator<( const ChannelIterator& a, const ChannelIterator& b ) { return a.m_index < b.m_index; }
		friend bool operator>( const ChannelIterator& a, const ChannelIterator& b ) { return b < a; }
		friend bool operator<=( const ChannelIterator& a, const ChannelIterator& b ) { return !( b < a ); }
		friend bool operator>=( const ChannelIterator& a, const ChannelIterator& b ) { return !( a < b ); }

	private:
		T* m_data;
		size_t m_index;
		const std::vector<size_t>* m_shape;
		const std::vector<size_t>* m_strides;
		size_t m_channels_total = 0;
		size_t m_n_samples      = 0;
		mutable value_type m_current;
	};

	template<typename T>
	class ConstChannelIterator
	{
	public:
		using iterator_category = std::random_access_iterator_tag;
		using value_type        = IHTANDAudioChannel<T>;
		using difference_type   = std::ptrdiff_t;
		using reference         = value_type&;
		using pointer           = value_type*;

		ConstChannelIterator( ) : m_data( nullptr ), m_index( 0 ), m_shape( nullptr ), m_strides( nullptr ), m_current( nullptr, 0 ) {}

		ConstChannelIterator( const T* data, size_t index, const std::vector<size_t>& shape, const std::vector<size_t>& strides )
		    : m_data( data )
		    , m_index( index )
		    , m_shape( &shape )
		    , m_strides( &strides )
		    , m_current( nullptr, 0 )
		{
			m_channels_total = shape.empty( ) ? 0 : std::accumulate( shape.begin( ), shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
			m_n_samples      = shape.empty( ) ? 0 : shape.back( );
		}

		const reference operator*( ) const
		{
			// compute offset into data for this channel
			size_t offset = 0;
			size_t idx    = m_index;
			// Iterate over dimensions in reverse (last dimension first, except the sample dimension)
			for( size_t rev_dim = m_shape->size( ) - 2 + 1; rev_dim-- > 0; )
			{
				size_t dim_size = ( *m_shape )[rev_dim];
				size_t coord    = idx % dim_size;
				idx /= dim_size;
				offset += coord * ( *m_strides )[rev_dim];
			}
			m_current = value_type( m_data + offset, m_n_samples );
			return m_current; // reference so auto& works
		}

		ConstChannelIterator& operator++( )
		{
			++m_index;
			return *this;
		}
		ConstChannelIterator operator++( int )
		{
			auto tmp = *this;
			++( *this );
			return tmp;
		}
		ConstChannelIterator& operator--( )
		{
			--m_index;
			return *this;
		}
		ConstChannelIterator operator--( int )
		{
			auto tmp = *this;
			--( *this );
			return tmp;
		}

		ConstChannelIterator& operator+=( difference_type n )
		{
			m_index += n;
			return *this;
		}
		ConstChannelIterator& operator-=( difference_type n )
		{
			m_index -= n;
			return *this;
		}

		const reference operator[]( difference_type n ) const
		{
			ConstChannelIterator tmp = *this;
			tmp += n;
			return *tmp;
		}

		friend ConstChannelIterator operator+( ConstChannelIterator it, difference_type n ) { return it += n; }
		friend ConstChannelIterator operator-( ConstChannelIterator it, difference_type n ) { return it -= n; }
		friend difference_type operator-( const ConstChannelIterator& a, const ConstChannelIterator& b ) { return a.m_index - b.m_index; }
		friend ConstChannelIterator operator+( difference_type n, ConstChannelIterator it ) { return it += n; }

		friend bool operator==( const ConstChannelIterator& a, const ConstChannelIterator& b ) { return a.m_index == b.m_index; }
		friend bool operator!=( const ConstChannelIterator& a, const ConstChannelIterator& b ) { return !( a == b ); }
		friend bool operator<( const ConstChannelIterator& a, const ConstChannelIterator& b ) { return a.m_index < b.m_index; }
		friend bool operator>( const ConstChannelIterator& a, const ConstChannelIterator& b ) { return b < a; }
		friend bool operator<=( const ConstChannelIterator& a, const ConstChannelIterator& b ) { return !( b < a ); }
		friend bool operator>=( const ConstChannelIterator& a, const ConstChannelIterator& b ) { return !( a < b ); }

	private:
		T* m_data;
		size_t m_index;
		const std::vector<size_t>* m_shape;
		const std::vector<size_t>* m_strides;
		size_t m_channels_total = 0;
		size_t m_n_samples      = 0;
		mutable value_type m_current;
	};

	template<typename T>
	class NonContChannelIterator
	{
	public:
		using iterator_category = std::random_access_iterator_tag;
		using value_type        = IHTANDAudioChannel<T>;
		using difference_type   = std::ptrdiff_t;
		using reference         = value_type&;
		using pointer           = value_type*;

		NonContChannelIterator( ) : m_data( nullptr ), m_index( 0 ), m_shape( nullptr ), m_current( nullptr, 0 ) {}

		NonContChannelIterator( const std::vector<T*>& data, size_t index, const std::vector<size_t>& shape )
		    : m_data( &data )
		    , m_index( index )
		    , m_shape( &shape )
		    , m_current( nullptr, 0 )
		{
			m_channels_total = shape.empty( ) ? 0 : std::accumulate( shape.begin( ), shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
			m_n_samples      = shape.empty( ) ? 0 : shape.back( );
		}

		reference operator*( ) const
		{
			m_current = value_type( ( *m_data )[m_index], m_n_samples );
			return m_current; // reference so auto& works
		}

		NonContChannelIterator& operator++( )
		{
			++m_index;
			return *this;
		}
		NonContChannelIterator operator++( int )
		{
			auto tmp = *this;
			++( *this );
			return tmp;
		}
		NonContChannelIterator& operator--( )
		{
			--m_index;
			return *this;
		}
		NonContChannelIterator operator--( int )
		{
			auto tmp = *this;
			--( *this );
			return tmp;
		}

		NonContChannelIterator& operator+=( difference_type n )
		{
			m_index += n;
			return *this;
		}
		NonContChannelIterator& operator-=( difference_type n )
		{
			m_index -= n;
			return *this;
		}

		reference operator[]( difference_type n ) const
		{
			NonContChannelIterator tmp = *this;
			tmp += n;
			return *tmp;
		}

		friend NonContChannelIterator operator+( NonContChannelIterator it, difference_type n ) { return it += n; }
		friend NonContChannelIterator operator-( NonContChannelIterator it, difference_type n ) { return it -= n; }
		friend difference_type operator-( const NonContChannelIterator& a, const NonContChannelIterator& b ) { return a.m_index - b.m_index; }
		friend NonContChannelIterator operator+( difference_type n, NonContChannelIterator it ) { return it += n; }

		friend bool operator==( const NonContChannelIterator& a, const NonContChannelIterator& b ) { return a.m_index == b.m_index; }
		friend bool operator!=( const NonContChannelIterator& a, const NonContChannelIterator& b ) { return !( a == b ); }
		friend bool operator<( const NonContChannelIterator& a, const NonContChannelIterator& b ) { return a.m_index < b.m_index; }
		friend bool operator>( const NonContChannelIterator& a, const NonContChannelIterator& b ) { return b < a; }
		friend bool operator<=( const NonContChannelIterator& a, const NonContChannelIterator& b ) { return !( b < a ); }
		friend bool operator>=( const NonContChannelIterator& a, const NonContChannelIterator& b ) { return !( a < b ); }

	private:
		const std::vector<T*>* m_data;
		size_t m_index;
		const std::vector<size_t>* m_shape;
		size_t m_channels_total = 0;
		size_t m_n_samples      = 0;
		mutable value_type m_current;
	};

	template<typename T>
	class ConstNonContChannelIterator
	{
	public:
		using iterator_category = std::random_access_iterator_tag;
		using value_type        = IHTANDAudioChannel<T>;
		using difference_type   = std::ptrdiff_t;
		using reference         = value_type&;
		using pointer           = value_type*;

		ConstNonContChannelIterator( ) : m_data( nullptr ), m_index( 0 ), m_shape( nullptr ), m_current( nullptr, 0 ) {}

		ConstNonContChannelIterator( const std::vector<T*>& data, size_t index, const std::vector<size_t>& shape )
		    : m_data( &data )
		    , m_index( index )
		    , m_shape( &shape )
		    , m_current( nullptr, 0 )
		{
			m_channels_total = shape.empty( ) ? 0 : std::accumulate( shape.begin( ), shape.end( ) - 1, size_t( 1 ), std::multiplies<size_t>( ) );
			m_n_samples      = shape.empty( ) ? 0 : shape.back( );
		}

		const reference operator*( ) const
		{
			m_current = value_type( ( *m_data )[m_index], m_n_samples );
			return m_current; // reference so auto& works
		}

		ConstNonContChannelIterator& operator++( )
		{
			++m_index;
			return *this;
		}
		ConstNonContChannelIterator operator++( int )
		{
			auto tmp = *this;
			++( *this );
			return tmp;
		}
		ConstNonContChannelIterator& operator--( )
		{
			--m_index;
			return *this;
		}
		ConstNonContChannelIterator operator--( int )
		{
			auto tmp = *this;
			--( *this );
			return tmp;
		}

		ConstNonContChannelIterator& operator+=( difference_type n )
		{
			m_index += n;
			return *this;
		}
		ConstNonContChannelIterator& operator-=( difference_type n )
		{
			m_index -= n;
			return *this;
		}

		const reference operator[]( difference_type n ) const
		{
			ConstNonContChannelIterator tmp = *this;
			tmp += n;
			return *tmp;
		}

		friend ConstNonContChannelIterator operator+( ConstNonContChannelIterator it, difference_type n ) { return it += n; }
		friend ConstNonContChannelIterator operator-( ConstNonContChannelIterator it, difference_type n ) { return it -= n; }
		friend difference_type operator-( const ConstNonContChannelIterator& a, const ConstNonContChannelIterator& b ) { return a.m_index - b.m_index; }
		friend ConstNonContChannelIterator operator+( difference_type n, ConstNonContChannelIterator it ) { return it += n; }

		friend bool operator==( const ConstNonContChannelIterator& a, const ConstNonContChannelIterator& b ) { return a.m_index == b.m_index; }
		friend bool operator!=( const ConstNonContChannelIterator& a, const ConstNonContChannelIterator& b ) { return !( a == b ); }
		friend bool operator<( const ConstNonContChannelIterator& a, const ConstNonContChannelIterator& b ) { return a.m_index < b.m_index; }
		friend bool operator>( const ConstNonContChannelIterator& a, const ConstNonContChannelIterator& b ) { return b < a; }
		friend bool operator<=( const ConstNonContChannelIterator& a, const ConstNonContChannelIterator& b ) { return !( b < a ); }
		friend bool operator>=( const ConstNonContChannelIterator& a, const ConstNonContChannelIterator& b ) { return !( a < b ); }

	private:
		const std::vector<T*>* m_data;
		size_t m_index;
		const std::vector<size_t>* m_shape;
		size_t m_channels_total = 0;
		size_t m_n_samples      = 0;
		mutable value_type m_current;
	};

	static_assert( std::random_access_iterator<ChannelIterator<float>> );
	static_assert( std::random_access_iterator<ConstChannelIterator<float>> );
	static_assert( std::random_access_iterator<NonContChannelIterator<float>> );
	static_assert( std::random_access_iterator<ConstNonContChannelIterator<float>> );
} // namespace IHTA::DSP

#endif // INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_ITERATORS_HPP