#include "IHTA/DSP/spatialization/ihta_spatialization.hpp"

#include "ihta_ambisonics.hpp"
#include "ihta_passthrough.hpp"

std::unique_ptr<IHTA::DSP::IHTASpatialization> IHTA::DSP::create_spatialization_processor( const SpatializationConfigBase_t& t_config )
{
	const auto config = t_config.variant( );

	if( rfl::holds_alternative<AmbisonicsConfig>( config ) )
	{
		const auto& ambi_config = rfl::get<AmbisonicsConfig>( config );

		AmbisonicsSpatialization::NormConvention norm_convention;

		switch( ambi_config.norm_convention.value_or( AmbisonicsNormConvention::SN3D ) )
		{
			case AmbisonicsNormConvention::N3D:
				norm_convention = AmbisonicsSpatialization::NormConvention::N3D;
				break;
			case AmbisonicsNormConvention::SN3D:
				norm_convention = AmbisonicsSpatialization::NormConvention::SN3D;
				break;
		}

		return std::make_unique<AmbisonicsSpatialization>( ambi_config.order, norm_convention );
	}
	if ( rfl::holds_alternative<PassthroughConfig>( config ) )
	{
		return std::make_unique<PassthroughSpatialization>( );
	}
	return nullptr;
}