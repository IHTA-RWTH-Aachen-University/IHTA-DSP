#include "IHTA/DSP/ihta_ndaudio_func.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

using namespace IHTA::DSP;

TEST_CASE( "IHTA_DSP::NdAudioView/sum", "[Required][NdAudioView]" )
{
	NdAudio<float> audio( 1, { 2, 3 } ); // 1 sample, shape [2, 3]
	// Fill audio with some test data
	float value = 1.0f;
	for( auto& channel: audio )
	{
		channel[0] = value++;
	}

	SECTION( "Sum along dimension 0" )
	{
		auto result = sum( audio, 0 );
		REQUIRE( result.n_channels( ) == 3 );
		REQUIRE( result.n_samples( ) == 1 );
		REQUIRE_THAT( result[0][0], Catch::Matchers::WithinAbs( 5.0f, 0.0001f ) );
		REQUIRE_THAT( result[1][0], Catch::Matchers::WithinAbs( 7.0f, 0.0001f ) );
		REQUIRE_THAT( result[2][0], Catch::Matchers::WithinAbs( 9.0f, 0.0001f ) );
	}
	SECTION( "Sum along dimension 1" )
	{
		auto result = sum( audio, 1 );
		REQUIRE( result.n_channels( ) == 2 );
		REQUIRE( result.n_samples( ) == 1 );
		REQUIRE_THAT( result[0][0], Catch::Matchers::WithinAbs( 6.0f, 0.0001f ) );
		REQUIRE_THAT( result[1][0], Catch::Matchers::WithinAbs( 15.0f, 0.0001f ) );
	}
}

TEST_CASE( "IHTA_DSP::NdAudioChannel/operators", "[Required][NdAudioChannel]" )
{
	SECTION( "Binary plus/minus" )
	{
		NdAudio<float> audio( 1, { 2 } );
		// Fill audio with some test data
		float value = 1.0f;
		for( auto& channel: audio )
		{
			channel[0] = value++;
		}

		auto channel1 = audio[0]; // First channel
		auto channel2 = audio[1]; // Second channel

		channel1 += channel2;
		REQUIRE_THAT( channel1[0], Catch::Matchers::WithinAbs( 3.0f, 0.0001f ) );

		channel1 -= channel2;
		REQUIRE_THAT( channel1[0], Catch::Matchers::WithinAbs( 1.0f, 0.0001f ) );
	}
}