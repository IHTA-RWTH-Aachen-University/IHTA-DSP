/**
 * \file ihta_spatialization.hpp
 * \brief Interface for spatialization processing classes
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

#ifndef INCLUDE_WATCHER_IHTA_DSP_IHTA_SPATIALIZATION_HPP
#define INCLUDE_WATCHER_IHTA_DSP_IHTA_SPATIALIZATION_HPP

#include "IHTA/DSP/configs.hpp"
#include "IHTA/DSP/ihta_processor.hpp"
#include "IHTA_DSP_export.h"

namespace IHTA::DSP
{
	struct Orientation
	{
		float azimuth;   ///< in degrees
		float elevation; ///< in degrees
	};

	template<typename T>
	class IHTASpatialization : public ProcessorInterface<T>
	{
	public:
		~IHTASpatialization( ) = default;

		virtual void set_orientations( const std::vector<Orientation>& t_orientations ) { m_orientations = t_orientations; }

		const std::vector<Orientation>& get_orientations( ) const { return m_orientations; }


	private:
		std::vector<Orientation> m_orientations;
	};

	template<typename T>
	std::unique_ptr<IHTASpatialization<T>> IHTA_DSP_EXPORT create_spatialization_processor( const SpatializationConfigBase_t& t_config );

} // namespace IHTA::DSP

#endif