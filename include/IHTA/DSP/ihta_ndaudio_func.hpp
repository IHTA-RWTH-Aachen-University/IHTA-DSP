/**
 * \file ihta_ndaudio_func.hpp
 * \brief Functions for NdAudio processing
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_FUNC_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_FUNC_HPP


#include <IHTA/DSP/ihta_ndaudio.hpp>
#include <IHTA/DSP/ihta_ndaudio_channel.hpp>
#include <IHTA_DSP_export.h>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace IHTA::DSP
{
	///
	/// \brief Sum the audio signals along a specified dimension.
	///
	/// The processing is done in place, modifying the input NdAudioView.
	/// The result is just a different view on the same data but with the specified dimension summed over.
	///
	template<typename T>
	NdAudioView<T> sum( const NdAudioView<T>& t_audio, size_t t_dimension = 0 )
	{
		if( t_dimension >= t_audio.channel_shape( ).size( ) )
		{
			throw std::out_of_range( "Dimension out of range for summation." );
		}

		auto output_slice = t_audio.slice_dim( t_dimension, 0 );

		for( size_t i = 1; i < t_audio.channel_shape( )[t_dimension]; ++i )
		{
			auto current_slice = t_audio.slice_dim( t_dimension, i );
			for( size_t ch = 0; ch < output_slice.n_channels( ); ++ch )
			{
				output_slice[ch] += current_slice[ch];
			}
		}

		return output_slice;
	}

	template<typename T>
	NdAudioView<T> sum( const NdAudio<T>& t_audio, size_t t_dimension = 0 )
	{
		return sum( t_audio.view( ), t_dimension );
	}


} // namespace IHTA::DSP

#endif // INCLUDE_WATCHER_IHTA_DSP_IHTA_NDAUDIO_ITERATORS_HPP