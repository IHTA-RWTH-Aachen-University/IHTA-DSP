#include "IHTA/DSP/spatialization/ihta_spatialization.hpp"

#include "ihta_ambisonics.hpp"
#include "ihta_passthrough.hpp"

#include <complex>

template<typename T>
std::unique_ptr<IHTA::DSP::IHTASpatialization<T>> IHTA::DSP::create_spatialization_processor( const SpatializationConfigBase_t& t_config )
{
	const auto config = t_config.variant( );

	if( rfl::holds_alternative<AmbisonicsConfig>( config ) )
	{
		const auto& ambi_config = rfl::get<AmbisonicsConfig>( config );

		typename AmbisonicsSpatialization<T>::NormConvention norm_convention;

		switch( ambi_config.norm_convention.value_or( AmbisonicsNormConvention::SN3D ) )
		{
			case AmbisonicsNormConvention::N3D:
				norm_convention = AmbisonicsSpatialization<T>::NormConvention::N3D;
				break;
			case AmbisonicsNormConvention::SN3D:
				norm_convention = AmbisonicsSpatialization<T>::NormConvention::SN3D;
				break;
		}

		return std::make_unique<AmbisonicsSpatialization<T>>( ambi_config.order, norm_convention );
	}
	if( rfl::holds_alternative<PassthroughConfig>( config ) )
	{
		return std::make_unique<PassthroughSpatialization<T>>( );
	}
	return nullptr;
}

// Explicit template instantiation
template IHTA_DSP_EXPORT std::unique_ptr<IHTA::DSP::IHTASpatialization<float>> IHTA::DSP::create_spatialization_processor<float>(
    const SpatializationConfigBase_t& t_config );
template IHTA_DSP_EXPORT std::unique_ptr<IHTA::DSP::IHTASpatialization<double>> IHTA::DSP::create_spatialization_processor<double>(
    const SpatializationConfigBase_t& t_config );
template IHTA_DSP_EXPORT std::unique_ptr<IHTA::DSP::IHTASpatialization<std::complex<float>>> IHTA::DSP::create_spatialization_processor<std::complex<float>>(
    const SpatializationConfigBase_t& t_config );
template IHTA_DSP_EXPORT std::unique_ptr<IHTA::DSP::IHTASpatialization<std::complex<double>>> IHTA::DSP::create_spatialization_processor<std::complex<double>>(
    const SpatializationConfigBase_t& t_config );