#include "IHTA/DSP/spatialization/ihta_spatialization.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

using namespace IHTA::DSP;

TEST_CASE( "IHTA::DSP::AmbisonicsSpatialization", "[Required][AmbisonicsSpatialization]" )
{
	SECTION( "Constructor and properties" )
	{
		AmbisonicsConfig config;
		config.order = GENERATE( 1, 2, 3, 5 ); // Example order
		const auto L = ( config.order + 1 ) * ( config.order + 1 );
		auto ambi    = create_spatialization_processor( config );


		REQUIRE( ambi != nullptr );

		REQUIRE( ambi->input_channel_shape( ) == std::vector<int>( { -1 } ) );
		REQUIRE( ambi->output_channel_shape( ) == std::vector<int>( { -1, static_cast<int>( L ) } ) );
	}

	SECTION( "Order 1 correct" )
	{
		AmbisonicsConfig config;
		config.order = 1; // First order
		const auto L = ( config.order + 1 ) * ( config.order + 1 );
		auto ambi    = create_spatialization_processor( config );

		REQUIRE( ambi != nullptr );

		std::vector<IHTASpatialization::Orientation> orientations = {
			{ 0.0f, 0.0f },   // Front
			{ 90.0f, 0.0f },  // Right
			{ 180.0f, 0.0f }, // Back
			{ 270.0f, 0.0f }, // Left
			{ 0.0f, 90.0f },  // Up
			{ 0.0f, -90.0f }  // Down
		};
		ambi->set_orientations( orientations );

		const auto& set_orientations = ambi->get_orientations( );
		REQUIRE( set_orientations.size( ) == orientations.size( ) );
		for( size_t i = 0; i < orientations.size( ); ++i )
		{
			REQUIRE( set_orientations[i].azimuth == orientations[i].azimuth );
			REQUIRE( set_orientations[i].elevation == orientations[i].elevation );
		}

		const size_t n_samples = 4;
		NdAudio<float> input( n_samples, { static_cast<size_t>( orientations.size( ) ) } );
		// Fill input with impulse signals for each channel
		for( size_t ch = 0; ch < orientations.size( ); ++ch )
		{
			input[{ ch }][0] = 1.0f; // Impulse at the start
		}
		NdAudio<float> output( n_samples, { static_cast<size_t>( orientations.size( ) ), L } ); // 4 output channels for first order

		// Validate audio context
		auto validation_error = ambi->validate_audio_context( input.shape( ), output.shape( ) );
		REQUIRE( !validation_error.has_value( ) );

		// Prepare processor
		ambi->prepare( 48000.0f, n_samples );

		// Process
		ambi->process( input.view( ), output.view( ) );

		auto channel_slice = output.slice_dim( 0, 0 ); // Front
		REQUIRE_THAT( channel_slice[0][0], Catch::Matchers::WithinAbs( 1.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[1][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[2][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[3][0], Catch::Matchers::WithinAbs( 1.7321f, 0.0001f ) );

		channel_slice = output.slice_dim( 0, 1 ); // Right
		REQUIRE_THAT( channel_slice[0][0], Catch::Matchers::WithinAbs( 1.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[1][0], Catch::Matchers::WithinAbs( 1.7321f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[2][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[3][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );

		channel_slice = output.slice_dim( 0, 2 ); // Back
		REQUIRE_THAT( channel_slice[0][0], Catch::Matchers::WithinAbs( 1.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[1][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[2][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[3][0], Catch::Matchers::WithinAbs( -1.7321f, 0.0001f ) );

		channel_slice = output.slice_dim( 0, 3 ); // Left
		REQUIRE_THAT( channel_slice[0][0], Catch::Matchers::WithinAbs( 1.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[1][0], Catch::Matchers::WithinAbs( -1.7321f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[2][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[3][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );

		channel_slice = output.slice_dim( 0, 4 ); // Up
		REQUIRE_THAT( channel_slice[0][0], Catch::Matchers::WithinAbs( 1.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[1][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[2][0], Catch::Matchers::WithinAbs( 1.7321f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[3][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );

		channel_slice = output.slice_dim( 0, 5 ); // Down
		REQUIRE_THAT( channel_slice[0][0], Catch::Matchers::WithinAbs( 1.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[1][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[2][0], Catch::Matchers::WithinAbs( -1.7321f, 0.0001f ) );
		REQUIRE_THAT( channel_slice[3][0], Catch::Matchers::WithinAbs( 0.f, 0.0001f ) );
	}
}