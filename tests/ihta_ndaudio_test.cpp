#include "IHTA/DSP/ihta_ndaudio.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

using namespace IHTA::DSP;

TEST_CASE( "IHTA_DSP::NdAudio", "[Required][NdAudio]" )
{
	SECTION( "Constructor single Channel" )
	{
		NdAudio<float> audio( 16 );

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
		NdAudio<float> audio( 16, { 2, 3 } );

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
	SECTION( "View from Audio" )
	{
		NdAudio<float> audio( 16, { 2, 3 } );
		const auto view = audio.view( );
		REQUIRE( view.n_channels( ) == audio.n_channels( ) );
		REQUIRE( view.n_samples( ) == audio.n_samples( ) );
		REQUIRE( view.data_size( ) == audio.data_size( ) );
		REQUIRE_THAT( view.shape( ), Catch::Matchers::Equals( audio.shape( ) ) );
		REQUIRE_THAT( view.channel_shape( ), Catch::Matchers::Equals( audio.channel_shape( ) ) );
	}
	SECTION( "Iterators/range access" )
	{
		const size_t n_samples    = 4;
		const size_t channel_jump = 10;
		NdAudio<float> audio( n_samples, { 2, 3 } );

		size_t channel_index = 0;
		for( auto& channel: audio )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( channel_index * channel_jump + i );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio.n_channels( ) );

		channel_index = 0;
		for( auto& channel: audio )
		{
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( channel_index * channel_jump + i ) );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio.n_channels( ) );
	}
	SECTION( "C-array conversion" )
	{
		NdAudio<float> audio( 4, { 2, 3 } );
		size_t count = 0;
		for( auto& channel: audio )
		{
			for( auto& sample: channel )
			{
				sample = static_cast<float>( count++ );
			}
		}

		auto carray          = audio.to_carray( );
		count                = 0;
		size_t channel_count = 0;
		for( const auto& shape: audio.channel_shape( ) )
		{
			for( size_t i = 0; i < shape; ++i )
			{
				for( size_t j = 0; j < audio.n_samples( ); ++j )
				{
					REQUIRE( carray[channel_count][j] == static_cast<float>( count ) );
					++count;
				}
				++channel_count;
			}
		}
	}
	SECTION( "From view" )
	{
		const size_t n_samples    = 4;
		const size_t channel_jump = 10;
		NdAudio<float> audio( n_samples, { 2, 3 } );

		size_t channel_index = 0;
		for( auto& channel: audio )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( channel_index * channel_jump + i );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio.n_channels( ) );

		auto view = audio.view( );
		NdAudio<float> audio_from_view( view );
		REQUIRE( audio_from_view.n_channels( ) == audio.n_channels( ) );
		REQUIRE( audio_from_view.n_samples( ) == audio.n_samples( ) );
		REQUIRE( audio_from_view.data_size( ) == audio.data_size( ) );
		REQUIRE_THAT( audio_from_view.shape( ), Catch::Matchers::Equals( audio.shape( ) ) );
		REQUIRE_THAT( audio_from_view.channel_shape( ), Catch::Matchers::Equals( audio.channel_shape( ) ) );

		channel_index = 0;
		for( size_t ch = 0; ch < audio.n_channels( ); ++ch )
		{
			const auto& original_channel = audio[ch];
			const auto& copied_channel   = audio_from_view[ch];
			REQUIRE( copied_channel.n_samples( ) == original_channel.n_samples( ) );
			for( size_t i = 0; i < copied_channel.n_samples( ); ++i )
			{
				CHECK( copied_channel[i] == original_channel[i] );
			}
		}
	}
	SECTION( "From smaller view" )
	{
		const size_t n_samples    = 4;
		NdAudio<float> audio( n_samples, { 2, 3 } );
		// Fill audio with some test data
		float value = 1.0f;
		for( auto& channel: audio )
		{
			for( auto& sample: channel )
			{
				sample = value++;
			}
		}

		auto view = audio.view( ).slice_dim( 0, 1 ); // Slice to shape [3, 4]
		NdAudio<float> audio_from_view( view );
		REQUIRE( audio_from_view.n_channels( ) == view.n_channels( ) );
		REQUIRE( audio_from_view.n_samples( ) == view.n_samples( ) );
		REQUIRE( audio_from_view.data_size( ) == view.data_size( ) );
		REQUIRE_THAT( audio_from_view.shape( ), Catch::Matchers::Equals( view.shape( ) ) );
		REQUIRE_THAT( audio_from_view.channel_shape( ), Catch::Matchers::Equals( view.channel_shape( ) ) );

		for( size_t ch = 0; ch < audio_from_view.n_channels( ); ++ch )
		{
			const auto& original_channel = view[ch];
			const auto& copied_channel   = audio_from_view[ch];
			REQUIRE( copied_channel.n_samples( ) == original_channel.n_samples( ) );
			for( size_t i = 0; i < copied_channel.n_samples( ); ++i )
			{
				CHECK( copied_channel[i] == original_channel[i] );
			}
		}
	}
}

TEST_CASE( "IHTA_DSP::NdAudioView", "[Required][NdAudioView]" )
{
	SECTION( "Constructor with shape" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		NdAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		REQUIRE( audio_view.n_channels( ) == 6 );
		REQUIRE( audio_view.n_samples( ) == 16 );
		REQUIRE( audio_view.data_size( ) == 16 * 2 * 3 );
		const auto shape = audio_view.shape( );
		REQUIRE( shape.size( ) == 3 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3, 16 } ) );
		const auto channel_shape = audio_view.channel_shape( );
		REQUIRE( channel_shape.size( ) == 2 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3 } ) );
	}

	SECTION( "Constructor with shape and strides" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		NdAudioView<float> audio_view( data.get( ), { 2, 16 }, { 48, 1 } );

		REQUIRE( audio_view.n_channels( ) == 2 );
		REQUIRE( audio_view.n_samples( ) == 16 );
		REQUIRE( audio_view.data_size( ) == 32 );
		const auto shape = audio_view.shape( );
		REQUIRE( shape.size( ) == 2 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 16 } ) );
		const auto channel_shape = audio_view.channel_shape( );
		REQUIRE( channel_shape.size( ) == 1 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2 } ) );
	}

	SECTION( "Iterators/range access" )
	{
		const size_t n_samples    = 4;
		const size_t channel_jump = 10;
		std::vector<float> data( n_samples * 2 * 3 );
		NdAudioView<float> audio_view( data.data( ), { 2, 3, n_samples } );

		size_t channel_index = 0;
		for( auto& channel: audio_view )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( channel_index * channel_jump + i );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );

		channel_index = 0;
		for( auto& channel: audio_view )
		{
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( channel_index * channel_jump + i ) );
				CHECK( data[channel_index * 4 + i] == static_cast<float>( channel_index * channel_jump + i ) );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );
	}

	SECTION( "C-array conversion" )
	{
		NdAudio<float> audio( 4, { 2, 3 } );
		size_t count = 0;
		for( auto& channel: audio )
		{
			for( auto& sample: channel )
			{
				sample = static_cast<float>( count++ );
			}
		}

		auto carray          = audio.view( ).to_carray( );
		count                = 0;
		size_t channel_count = 0;
		for( const auto& shape: audio.channel_shape( ) )
		{
			for( size_t i = 0; i < shape; ++i )
			{
				for( size_t j = 0; j < audio.n_samples( ); ++j )
				{
					REQUIRE( carray[channel_count][j] == static_cast<float>( count ) );
					++count;
				}
				++channel_count;
			}
		}
	}

	SECTION( "2D C-array constructor" )
	{
		const size_t n_samples    = 4;
		const size_t num_channels = 6;
		std::vector<std::unique_ptr<float[]>> owned_data( num_channels );
		std::vector<float*> data( num_channels );
		for( size_t i = 0; i < data.size( ); ++i )
		{
			owned_data[i] = std::make_unique<float[]>( n_samples );
			data[i]       = owned_data[i].get( );
		}
		NdAudioView<float> audio_view( data.data( ), { 2, 3, n_samples } );
		REQUIRE( audio_view.n_channels( ) == num_channels );
		REQUIRE( audio_view.n_samples( ) == n_samples );
		REQUIRE( audio_view.data_size( ) == n_samples * num_channels );
		const auto shape = audio_view.shape( );
		REQUIRE( shape.size( ) == 3 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3, n_samples } ) );
		const auto channel_shape = audio_view.channel_shape( );
		REQUIRE( channel_shape.size( ) == 2 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3 } ) );

		size_t channel_index = 0;
		for( auto& channel: audio_view )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( channel_index * 10 + i );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );
		channel_index = 0;
		for( auto& channel: audio_view )
		{
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( channel_index * 10 + i ) );
				CHECK( data[channel_index][i] == static_cast<float>( channel_index * 10 + i ) );
			}
			++channel_index;
		}
	}

	SECTION( "Linear channel access" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		NdAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		for( size_t ch = 0; ch < audio_view.n_channels( ); ++ch )
		{
			auto channel = audio_view[ch];
			REQUIRE( channel.n_samples( ) == 16 );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( ch * 10 + i );
			}
		}

		for( size_t ch = 0; ch < audio_view.n_channels( ); ++ch )
		{
			auto channel = audio_view[ch];
			REQUIRE( channel.n_samples( ) == 16 );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( ch * 10 + i ) );
				CHECK( data[ch * 16 + i] == static_cast<float>( ch * 10 + i ) );
			}
		}

		REQUIRE_THROWS_AS( audio_view[6], std::out_of_range );
		REQUIRE_THROWS_AS( audio_view[100], std::out_of_range );
		REQUIRE_NOTHROW( audio_view[5] );
		REQUIRE_NOTHROW( audio_view[0] );
	}
}

TEST_CASE( "IHTA_DSP::NdAudioChannel", "[Required][NdAudioChannel]" )
{
	SECTION( "Constructor and properties" )
	{
		auto data = std::make_unique<float[]>( 16 );
		NdAudioChannel<float> channel( data.get( ), 16 );

		REQUIRE( channel.n_samples( ) == 16 );
		REQUIRE( channel.data( ) == data.get( ) );
	}

	SECTION( "operator[], exceptions" )
	{
		auto data = std::make_unique<float[]>( 16 );
		NdAudioChannel<float> channel( data.get( ), 16 );

		REQUIRE_THROWS_AS( channel[16], std::out_of_range );
		REQUIRE_THROWS_AS( channel[100], std::out_of_range );
		REQUIRE_NOTHROW( channel[15] );
		REQUIRE_NOTHROW( channel[0] );
	}

	SECTION( "operator[], data access and modification" )
	{
		auto data = std::make_unique<float[]>( 16 );
		NdAudioChannel<float> channel( data.get( ), 16 );

		for( size_t i = 0; i < 16; ++i )
		{
			channel[i] = static_cast<float>( i );
		}
		for( size_t i = 0; i < 16; ++i )
		{
			REQUIRE( channel[i] == static_cast<float>( i ) );
			REQUIRE( data[i] == static_cast<float>( i ) );
		}
	}

	SECTION( "Iterators/range access" )
	{
		std::vector<float> data( 16 );
		NdAudioChannel<float> channel( data.data( ), 16 );
		for( size_t i = 0; i < 16; ++i )
		{
			data[i] = static_cast<float>( i );
		}
		for( auto& sample: channel )
		{
			sample *= 2.0f;
		}
		for( size_t i = 0; i < 16; ++i )
		{
			REQUIRE( channel[i] == static_cast<float>( i ) * 2.0f );
			REQUIRE( data[i] == static_cast<float>( i ) * 2.0f );
		}
	}
}

TEST_CASE( "IHTA_DSP::NdAudioView/slice_dim", "[Required][NdAudioView]" )
{
	SECTION( "Exceptions" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		NdAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		REQUIRE_THROWS_AS( audio_view.slice_dim( 2, 0 ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.slice_dim( 3, 0 ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.slice_dim( 0, 2 ), std::out_of_range );

		NdAudioView<float> audio_view_1d( data.get( ), { 16 } );
		REQUIRE_THROWS_AS( audio_view_1d.slice_dim( 0, 0 ), std::runtime_error );
	}

	SECTION( "Slicing Correct" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		NdAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		auto slice0 = audio_view.slice_dim( 0, 1 );
		REQUIRE( slice0.n_channels( ) == 3 );
		REQUIRE( slice0.n_samples( ) == 16 );
		REQUIRE( slice0.data_size( ) == 48 );
		REQUIRE_THAT( slice0.shape( ), Catch::Matchers::Equals( std::vector<size_t> { 3, 16 } ) );

		auto slice1 = audio_view.slice_dim( 1, 2 );
		REQUIRE( slice1.n_channels( ) == 2 );
		REQUIRE( slice1.n_samples( ) == 16 );
		REQUIRE( slice1.data_size( ) == 32 );
		REQUIRE_THAT( slice1.shape( ), Catch::Matchers::Equals( std::vector<size_t> { 2, 16 } ) );
	}

	SECTION( "Slicing correct, data access" )
	{
		std::vector<float> data( 16 * 2 * 3 );
		for( size_t i = 0; i < data.size( ); ++i )
		{
			data[i] = static_cast<float>( i );
		}
		NdAudioView<float> audio_view( data.data( ), { 2, 3, 16 } );

		auto slice0 = audio_view.slice_dim( 0, 1 );
		REQUIRE( slice0[{ 0 }].data( ) == data.data( ) + 48 );
		REQUIRE( slice0[{ 1 }].data( ) == data.data( ) + 64 );
		REQUIRE( slice0[{ 2 }].data( ) == data.data( ) + 80 );
		REQUIRE( slice0[{ 0 }][0] == 48.0f );
		REQUIRE( slice0[{ 2 }][15] == 95.0f );

		auto slice1 = audio_view.slice_dim( 1, 2 );
		REQUIRE( slice1[{ 0 }].data( ) == data.data( ) + 32 );
		REQUIRE( slice1[{ 1 }].data( ) == data.data( ) + 80 );
		REQUIRE( slice1[{ 0 }][0] == 32.0f );
		REQUIRE( slice1[{ 1 }][15] == 95.0f );

		// test that we can modify data through the slice
		slice1[{ 0 }][0] = -1.0f;
		REQUIRE( data[32] == -1.0f );
	}
}

TEST_CASE( "IHTA_DSP::NdAudioView/channel_slice", "[Required][NdAudioView]" )
{
	SECTION( "Exceptions" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		NdAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		REQUIRE_THROWS_AS( audio_view.channel_slice( { 0, 3 } ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { 2, 0 } ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { 0, 0, 0 } ), std::invalid_argument );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { 0 } ), std::invalid_argument );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { } ), std::invalid_argument );

		NdAudioView<float> audio_view_1d( data.get( ), { 16 } );
		REQUIRE_NOTHROW( audio_view_1d.channel_slice( { } ) );
		REQUIRE_THROWS_AS( audio_view_1d.channel_slice( { 0 } ), std::invalid_argument );
		REQUIRE_THROWS_AS( audio_view_1d.channel_slice( { 1 } ), std::invalid_argument );
	}

	SECTION( "Slicing Correct" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		NdAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		auto slice0 = audio_view.channel_slice( { 1, 2 } );
		REQUIRE( slice0.n_samples( ) == 16 );

		auto slice1 = audio_view.channel_slice( { 0, 0 } );
		REQUIRE( slice1.n_samples( ) == 16 );
	}

	SECTION( "Slicing correct, data access and modification" )
	{
		std::vector<float> data( 16 * 2 );
		for( size_t i = 0; i < data.size( ); ++i )
		{
			data[i] = static_cast<float>( i );
		}
		NdAudioView<float> audio_view( data.data( ), { 2, 16 } );

		auto slice0 = audio_view[{ 0 }];
		REQUIRE( slice0.data( ) == data.data( ) ); // (0 * stride[0]) = (0 * 16) = 0
		REQUIRE( slice0.data( )[0] == 0.0f );
		REQUIRE( slice0.data( )[15] == 15.0f );


		auto slice1 = audio_view[{ 1 }];
		REQUIRE( slice1.data( ) == data.data( ) + 16 ); // (1 * stride[0]) = (1 * 16) = 16
		REQUIRE( slice1.data( )[0] == 16.0f );
		REQUIRE( slice1.data( )[15] == 31.0f );

		// test that we can modify data through the slice
		slice1.data( )[0] = -1.0f;
		REQUIRE( data[16] == -1.0f );
	}
}

TEST_CASE( "IHTA_DSP::NdAudioView/make_ndaudio_view", "[Required][NdAudioView]" )
{
	const size_t n_samples    = 4;
	const size_t channel_jump = 10;
	const size_t n_channels   = 3;

	const auto audio_view_check = [&]( const NdAudioView<float>& audio_view )
	{
		REQUIRE( audio_view.n_channels( ) == n_channels );
		REQUIRE( audio_view.n_samples( ) == n_samples );
		REQUIRE( audio_view.data_size( ) == n_channels * n_samples );
		REQUIRE_THAT( audio_view.shape( ), Catch::Matchers::Equals( std::vector<size_t> { n_channels, n_samples } ) );

		size_t channel_index = 0;
		for( auto& channel: audio_view )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( channel_index * channel_jump + i ) );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );
	};

	SECTION( "From std::vector<std::vector<T>>" )
	{
		std::vector<std::vector<float>> channel_data( n_channels, std::vector<float>( n_samples ) );
		for( size_t ch = 0; ch < n_channels; ++ch )
		{
			for( size_t i = 0; i < n_samples; ++i )
			{
				channel_data[ch][i] = static_cast<float>( ch * channel_jump + i );
			}
		}
		const auto audio_view = make_ndaudio_view( channel_data );
		audio_view_check( audio_view );
	}

	SECTION( "From std::vector<std::valarray<T>>" )
	{
		std::vector<std::valarray<float>> channel_data( n_channels, std::valarray<float>( n_samples ) );
		for( size_t ch = 0; ch < n_channels; ++ch )
		{
			for( size_t i = 0; i < n_samples; ++i )
			{
				channel_data[ch][i] = static_cast<float>( ch * channel_jump + i );
			}
		}
		const auto audio_view = make_ndaudio_view( channel_data );
		audio_view_check( audio_view );
	}
}
