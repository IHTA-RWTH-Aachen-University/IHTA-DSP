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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_PASSTHROUGH_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_PASSTHROUGH_HPP

#include "IHTA/DSP/spatialization/ihta_spatialization.hpp"
#include "IHTA_DSP_export.h"

namespace IHTA::DSP
{
	template<typename T>
	class PassthroughSpatialization : public IHTASpatialization<T>
	{
	public:
		explicit PassthroughSpatialization( )
		{
			m_input_channel_shape  = { -1 };
			m_output_channel_shape = { -1 };
		}
		~PassthroughSpatialization( ) override = default;

		const std::vector<int> input_channel_shape( ) const override { return m_input_channel_shape; }
		const std::vector<int> output_channel_shape( ) const override { return m_output_channel_shape; }

		std::optional<std::string> validate_audio_context( const std::vector<size_t>& t_input_data_shape,
		                                                   const std::vector<size_t>& t_output_data_shape ) const noexcept override
		{
			if( t_input_data_shape != t_output_data_shape )
			{
				return "Input and output data shape must be identical for passthrough spatialization.";
			}
			return std::nullopt;
		}

		void process_impl( const NdAudioView<T>& t_input, NdAudioView<T>& t_output ) override {
			for (size_t ch = 0; ch < t_input.n_channels(); ++ch) {
				std::copy(t_input[ch].data(), t_input[ch].data() + t_input.n_samples(), t_output[ch].data());
			}
		}

		void prepare( float, size_t ) override {}

	private:
		std::vector<int> m_input_channel_shape;
		std::vector<int> m_output_channel_shape;
	};
} // namespace IHTA::DSP

#endif