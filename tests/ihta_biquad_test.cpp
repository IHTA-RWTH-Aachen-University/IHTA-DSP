#include <IHTA/DSP/ihta_biquad.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_all.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include <filesystem>
#include <numbers>
#include <rfl.hpp>
#include <rfl/json.hpp>

// TODO remove
#include <IHTA/DSP/ihta_iir.hpp>

using namespace IHTA::DSP;

struct BiquadReference
{
	std::vector<float> a;
	std::vector<float> b;
	std::vector<float> input_signal;
	std::vector<float> output_signal_1;
	std::vector<float> output_signal_2;
	std::vector<float> frequencies;
	std::vector<float> frequency_response_mag;
	std::vector<float> frequency_response_phase;
};

TEST_CASE( "IHTA::DSP::BiquadFilter/lowpass", "[IHTA][DSP][Required][BiquadFilter]" )
{
	const auto resource_path = std::filesystem::path( TEST_RESOURCES ) / "biquad_reference.json";
	REQUIRE( std::filesystem::exists( resource_path ) );

	const auto parse_result = rfl::json::load<BiquadReference>( resource_path.string( ) );

	REQUIRE( parse_result );

	const auto scipy_reference = parse_result.value( );

	BiquadFilter filter;
	filter.setCoefficients( { scipy_reference.b[0], scipy_reference.b[1], scipy_reference.b[2], scipy_reference.a[1], scipy_reference.a[2] } ); // a[0] is assumed to be 1

	std::vector<float> block = scipy_reference.input_signal;

	filter.processBlock( block );

	for( size_t i = 0; i < block.size( ); ++i )
	{
		CHECK_THAT( block[i], Catch::Matchers::WithinAbs( scipy_reference.output_signal_1[i], 1e-4f ) );
	}

	block = scipy_reference.input_signal;

	filter.processBlock( block );

	for( size_t i = 0; i < block.size( ); ++i )
	{
		CHECK_THAT( block[i], Catch::Matchers::WithinAbs( scipy_reference.output_signal_2[i], 1e-4f ) );
	}
}

TEST_CASE( "IHTA::DSP::BiquadFilter/reset", "[IHTA][DSP][Required][BiquadFilter]" )
{
	BiquadFilter filter;
	filter.setCoefficients( { 1, 0, 0, 0, 0 } ); // Passthrough

	std::vector<float> block = { 1.0f, 2.0f, 3.0f };
	filter.processBlock( block );

	filter.reset( );
	std::vector<float> reset_block = { 4.0f };
	filter.processBlock( reset_block );

	REQUIRE_THAT( reset_block[0], Catch::Matchers::WithinAbs( 4.0f, 1e-5f ) );
}

TEST_CASE( "IHTA::DSP::BiquadFilter/transferFunction", "[IHTA][DSP][Required][BiquadFilter]" )
{
	const auto resource_path = std::filesystem::path( TEST_RESOURCES ) / "biquad_reference.json";
	REQUIRE( std::filesystem::exists( resource_path ) );

	const auto parse_result = rfl::json::load<BiquadReference>( resource_path.string( ) );

	REQUIRE( parse_result );

	const auto scipy_reference = parse_result.value( );

	BiquadFilter filter;
	filter.setCoefficients( { scipy_reference.b[0], scipy_reference.b[1], scipy_reference.b[2], scipy_reference.a[1], scipy_reference.a[2] } ); // a[0] is assumed to be 1

	for( size_t i = 0; i < scipy_reference.frequencies.size( ); ++i )
	{
		const auto H     = filter.transferFunction( scipy_reference.frequencies[i], 48000.0f );
		const auto mag   = std::abs( H );
		const auto phase = std::arg( H );

		CHECK_THAT( mag, Catch::Matchers::WithinAbs( scipy_reference.frequency_response_mag[i], 1e-4f ) );
		CHECK_THAT( phase, Catch::Matchers::WithinAbs( scipy_reference.frequency_response_phase[i], 1e-4f ) );
	}
}