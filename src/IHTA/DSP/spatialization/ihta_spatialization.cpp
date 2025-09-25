#include "IHTA/DSP/spatialization/ihta_spatialization.hpp"


std::unique_ptr<IHTA::DSP::IHTASpatialization> IHTA::DSP::create_spatialization_processor( const SpatializationConfigBase_t& t_config )
{
	const auto config = t_config.variant( );

	if( rfl::holds_alternative<AmbisonicsConfig>( config ) )
	{
		[[maybe_unused]] const auto& ambi_config = rfl::get<AmbisonicsConfig>( config );
	}
	return nullptr;
}