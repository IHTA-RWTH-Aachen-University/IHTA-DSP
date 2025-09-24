#include "IHTA/DSP/ihta_ndaudio.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

using namespace IHTA::DSP;

TEST_CASE( "IHTA_DSP::IHTANDAudio", "[Required][IHTANDAudio]" )
{
	SECTION( "Constructor single Channel" )
	{
		IHTANDAudio<float> audio( 16 );

		REQUIRE( audio.n_channels( ) == 1 );
		REQUIRE( audio.n_samples( ) == 16 );
		REQUIRE( audio.data_size( ) == 16 );
		const auto shape = audio.shape( );
		REQUIRE( shape.size( ) == 1 );
		REQUIRE_THAT( audio.shape( ), Catch::Matchers::Equals( std::vector<size_t> { 16 } ) );
		const auto channel_shape = audio.channel_shape( );
		REQUIRE( channel_shape.size( ) == 0 );
		REQUIRE_THAT( audio.channel_shape( ), Catch::Matchers::Equals( std::vector<size_t> { } ) );
		REQUIRE( audio.strides( ).size( ) == 1 );
		REQUIRE_THAT( audio.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 1 } ) );
	}
	SECTION( "Constructor multi-channel" )
	{
		IHTANDAudio<float> audio( 16, { 2, 3 } );

		REQUIRE( audio.n_channels( ) == 6 );
		REQUIRE( audio.n_samples( ) == 16 );
		REQUIRE( audio.data_size( ) == 16 * 2 * 3 );
		const auto shape = audio.shape( );
		REQUIRE( shape.size( ) == 3 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3, 16 } ) );
		const auto channel_shape = audio.channel_shape( );
		REQUIRE( channel_shape.size( ) == 2 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3 } ) );
		REQUIRE( audio.strides( ).size( ) == 3 );
		REQUIRE_THAT( audio.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 48, 16, 1 } ) );
	}
}