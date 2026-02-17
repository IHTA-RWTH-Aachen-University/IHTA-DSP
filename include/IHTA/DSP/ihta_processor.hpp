/**
 * \file ihta_processor.hpp
 * \brief Interface for processing classes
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_PROCESSOR_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_PROCESSOR_HPP

#include "IHTA/DSP/ihta_ndaudio.hpp"

#include <IHTA_DSP_export.h>
#include <optional>
#include <span>
#include <string>

namespace IHTA::DSP
{
	template<typename T>
	class ProcessorInterface
	{
	public:
		virtual ~ProcessorInterface( ) = default;

		virtual const std::vector<int> input_channel_shape( ) const = 0;

		virtual const std::vector<int> output_channel_shape( ) const = 0;

		virtual void prepare( float t_sample_rate, size_t t_samples_per_block ) = 0;

		virtual std::optional<std::string> validate_audio_context( const std::vector<size_t>& /* t_input_data_shape */,
		                                                           const std::vector<size_t>& /* t_output_data_shape */ ) const noexcept
		{
			return std::nullopt;
		}

		void process( const NdAudioView<T>& t_input, NdAudioView<T>& t_output ) { process_impl( t_input, t_output ); }

		void process( const NdAudioView<T>& t_input, NdAudioView<T>&& t_output ) { process_impl( t_input, t_output ); }

		void process( NdAudioView<T>& t_data )
		{
			if( !ProcessorInterface::channel_shapes_compatible( t_data.channel_shape( ), output_channel_shape( ) ) )
			{
				throw std::invalid_argument( "Output data shape is incompatible with processor output shape." );
			}
			process_impl( t_data, t_data );
		}

		void process( NdAudioView<T>&& t_data ) { process( t_data ); }

		void process( const T* t_input, const std::vector<size_t>& t_input_shape, T* t_output, const std::vector<size_t>& t_output_shape )
		{
			const NdAudioView<T> input_view( const_cast<T*>( t_input ), t_input_shape );
			NdAudioView<T> output_view( t_output, t_output_shape );

			process_impl( input_view, output_view );
		}

		void process( T* t_data, std::vector<size_t> t_data_shape )
		{
			NdAudioView<T> data_view( t_data, t_data_shape );
			process( data_view, data_view );
		}

		void process( const T** t_input, const std::vector<size_t>& t_input_shape, T** t_output, const std::vector<size_t>& t_output_shape )
		{
			const NdAudioView<T> input_view( const_cast<T**>( t_input ), t_input_shape );
			NdAudioView<T> output_view( t_output, t_output_shape );

			process_impl( input_view, output_view );
		}

		void process( T** t_data, std::vector<size_t> t_data_shape )
		{
			NdAudioView<T> data_view( t_data, t_data_shape );
			process( data_view, data_view );
		}

		void process( const std::vector<T>& t_input, std::vector<T>& t_output )
		{
			process( t_input.data( ), { t_input.size( ) }, t_output.data( ), { t_output.size( ) } );
		}

		void process( std::vector<T>& data ) { process( data, data ); }

		void process( const std::vector<std::vector<T>>& input, std::vector<std::vector<T>>& output )
		{
			const auto input_view = make_ndaudio_view( input );
			auto output_view      = make_ndaudio_view( output );
			process( input_view, output_view );
		}

		void process( std::vector<std::vector<T>>& data ) { process( data, data ); }

		void process( const std::vector<std::valarray<T>>& input, std::vector<std::valarray<T>>& output )
		{
			const auto input_view = make_ndaudio_view( input );
			auto output_view      = make_ndaudio_view( output );
			process( input_view, output_view );
		}

		void process( std::vector<std::valarray<T>>& data ) { process( data, data ); }

	protected:
		virtual void process_impl( const NdAudioView<T>& t_input, NdAudioView<T>& t_output ) = 0;

		static bool channel_shapes_compatible( std::vector<size_t> t_shape, const std::vector<int>& t_channel_shape )
		{
			if( t_shape.size( ) < t_channel_shape.size( ) )
			{
				return false;
			}
			for( size_t i = 0; i < t_channel_shape.size( ); ++i )
			{
				if( t_channel_shape[i] != -1 && t_shape[i] != static_cast<size_t>( t_channel_shape[i] ) )
				{
					return false;
				}
			}
			return true;
		}
	};
} // namespace IHTA::DSP

#endif
