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
		config.order           = GENERATE( 1, 2, 3, 5 ); // Example order
		config.norm_convention = AmbisonicsNormConvention::N3D;
		const auto L           = ( config.order + 1 ) * ( config.order + 1 );
		auto ambi              = create_spatialization_processor( config );


		REQUIRE( ambi != nullptr );

		REQUIRE( ambi->input_channel_shape( ) == std::vector<int>( { -1 } ) );
		REQUIRE( ambi->output_channel_shape( ) == std::vector<int>( { -1, static_cast<int>( L ) } ) );
	}

	SECTION( "Order 1 correct" )
	{
		AmbisonicsConfig config;
		config.order           = 1; // First order
		config.norm_convention = AmbisonicsNormConvention::N3D;
		const auto L           = ( config.order + 1 ) * ( config.order + 1 );
		auto ambi              = create_spatialization_processor( config );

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

	SECTION( "Order 5" )
	{
		AmbisonicsConfig config;
		config.order           = 5; // Fifth order
		config.norm_convention = AmbisonicsNormConvention::N3D;
		const auto L           = ( config.order + 1 ) * ( config.order + 1 );
		auto ambi              = create_spatialization_processor( config );

		REQUIRE( ambi != nullptr );

		std::vector<IHTASpatialization::Orientation> orientations = { { 31.41f, -27.31f } };
		ambi->set_orientations( orientations );
		REQUIRE( ambi->get_orientations( ).size( ) == orientations.size( ) );

		const size_t n_samples = 4;
		NdAudio<float> input( n_samples, { static_cast<size_t>( orientations.size( ) ) } );
		// Fill input with impulse signals for each channel
		for( size_t ch = 0; ch < orientations.size( ); ++ch )
		{
			input[{ ch }][0] = 1.0f; // Impulse at the start
		}
		NdAudio<float> output( n_samples, { static_cast<size_t>( orientations.size( ) ), L } );

		// Validate audio context
		auto validation_error = ambi->validate_audio_context( input.shape( ), output.shape( ) );
		REQUIRE( !validation_error.has_value( ) );

		// Prepare processor
		ambi->prepare( 48000.0f, n_samples );

		// Process
		ambi->process( input.view( ), output.view( ) );

		std::array<float, 36> expected_values = { 1,       0.8021,  -0.7947, 1.313,   1.36,  -0.8228, -0.412,  -1.348, 0.6984,  1.463,    -1.651, 0.03939,
			                                      1.182,   0.06451, -0.8477, -0.1082, 1.124, -2.014,  0.5577,  0.7692, -0.6616, 1.26,     0.2864, 0.149,
			                                      -0.8058, 0.5025,  -1.71,   1.085,   1.009, -0.7558, -0.5814, -1.238, 0.518,   -0.08027, 1.226,  -1.187 };

		for( size_t i = 0; i < expected_values.size( ); ++i )
		{
			const auto expected_val = expected_values[i];
			const auto result_val   = output[{ 0, i }][0];
			INFO( "Channel " << i + 1 << ": expected " << expected_val << ", got " << result_val );
			CHECK_THAT( result_val, Catch::Matchers::WithinAbs( expected_val, 0.001f ) );
		}
	}

	SECTION( "Order 5, SN3D" )
	{
		AmbisonicsConfig config;
		config.order           = 5; // Fifth order
		config.norm_convention = AmbisonicsNormConvention::SN3D;
		const auto L           = ( config.order + 1 ) * ( config.order + 1 );
		auto ambi              = create_spatialization_processor( config );

		REQUIRE( ambi != nullptr );

		std::vector<IHTASpatialization::Orientation> orientations = { { 31.41f, -27.31f } };
		ambi->set_orientations( orientations );
		REQUIRE( ambi->get_orientations( ).size( ) == orientations.size( ) );

		const size_t n_samples = 4;
		NdAudio<float> input( n_samples, { static_cast<size_t>( orientations.size( ) ) } );
		// Fill input with impulse signals for each channel
		for( size_t ch = 0; ch < orientations.size( ); ++ch )
		{
			input[{ ch }][0] = 1.0f; // Impulse at the start
		}
		NdAudio<float> output( n_samples, { static_cast<size_t>( orientations.size( ) ), L } );

		// Validate audio context
		auto validation_error = ambi->validate_audio_context( input.shape( ), output.shape( ) );
		REQUIRE( !validation_error.has_value( ) );

		// Prepare processor
		ambi->prepare( 48000.0f, n_samples );

		// Process
		ambi->process( input.view( ), output.view( ) );

		std::array<float, 36> expected_values = { 1,       0.4631,  -0.4588, 0.7583,   0.6082, -0.368,  -0.1842, -0.6026, 0.3123,  0.5531,  -0.624,  0.01489,
			                                      0.4468,  0.02438, -0.3204, -0.04091, 0.3746, -0.6714, 0.1859,  0.2564,  -0.2205, 0.4199,  0.09546, 0.04966,
			                                      -0.2686, 0.1515,  -0.5156, 0.3272,   0.3042, -0.2279, -0.1753, -0.3732, 0.1562,  -0.0242, 0.3697,  -0.3578 };

		for( size_t i = 0; i < expected_values.size( ); ++i )
		{
			const auto expected_val = expected_values[i];
			const auto result_val   = output[{ 0, i }][0];
			INFO( "Channel " << i + 1 << ": expected " << expected_val << ", got " << result_val );
			CHECK_THAT( result_val, Catch::Matchers::WithinAbs( expected_val, 0.001f ) );
		}
	}
}