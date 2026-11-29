//---------------------------------------------------------------------------
// The checks of what a host does to a plugin that the physics never sees:
// --clock, --glstate, --construct. Included after time.inc.
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// --clock
//
// Resolume's clock, as a Session with `millis` sends it: SetTime in
// milliseconds from ~499 million, the unit left to the plugin's own vote, and
// a wall clock with an origin of its own. Four claims:
//
//   hand-over  the effect at 24 fps, 120 host frames at 60 Hz. The vote
//              settles on milliseconds, every frame steps the film by exactly
//              24 / 60 of a frame -- the frame the vote settles on too -- and
//              the film ends 24 x 119 / 60 frames from where it started. A
//              step taken across the two clocks' origins is clamped to a
//              quarter of a second: six film frames in one host frame.
//   countdown  the leader source on the same clock: the gate shows leader
//              frame floor( 0.4 n ) on every host frame n, so PICTURE START
//              to the picture is eight seconds from the first frame.
//   repeats    every instant drawn three times, the wall moving 0.3 ms
//              between the draws: the film, the strip and the vote are
//              exactly the once-drawn run's after every instant, and so is
//              the last picture, to the bit (a moving strip, so a shift of a
//              fraction of a pixel shows).
//   stopped    a host clock that never moves (the vote can never settle):
//              eight repeats are held, then every draw counts again, on the
//              wall -- the strip does not freeze.
//===========================================================================
int runClock( int width, int height, int /*perturb*/ = 0, bool quiet = false )
{
	int failures = 0;

	//The hand-over.
	{
		Session s( true );
		s.millis = true;
		applyAll( *s.plugin, { { "Mode", "Cell" }, { "Rate", "24 fps" }, { "Frames", "Live" } } );
		if( !s.begin( width, height ) )
			return 1;
		const int frames = 120;
		double worst = 0.0, first = 0.0, last = 0.0, prev = 0.0;
		int worstAt = -1, settledAt = -1;
		for( int frame = 0; frame < frames; ++frame )
		{
			s.render( frame, buildFlat( width, height, 0.5f ) );
			const double film = s.plugin->StateForTest().film;
			if( settledAt < 0 && s.plugin->ClockScaleForTest() != 0.0 )
				settledAt = frame;
			if( frame == 0 )
				first = film;
			else
			{
				const double off = std::fabs( film - prev - 0.4 );
				if( off > worst )
				{
					worst   = off;
					worstAt = frame;
				}
			}
			prev = last = film;
		}
		const double scale = s.plugin->ClockScaleForTest();
		s.end();
		const double total = last - first, want = 24.0 * ( frames - 1 ) / 60.0;
		const bool ok      = scale == 0.001 && worst <= 1e-6 && std::fabs( total - want ) <= 1e-6;
		if( !quiet )
			std::printf( "clock, the hand-over: the vote settled on %s at host frame %d; every step of the film within %.3g of 0.4 frames "
			             "(worst at host frame %d); %.6f frames in %d host frames against %.6f  %s\n",
			             scale == 0.001 ? "milliseconds" : scale == 1.0 ? "SECONDS" : "NOTHING", settledAt, worst, worstAt, total,
			             frames - 1, want, verdict( ok ) );
		failures += ok ? 0 : 1;
	}

	//The countdown.
	{
		Session s( false );
		s.millis = true;
		applyAll( *s.plugin, { { "Mode", "Cell" }, { "Rate", "24 fps" }, { "Loop", "0" } } );
		if( !s.begin( width, height ) )
			return failures + 1;
		const int frames = 60;
		int wrong = 0, firstWrong = -1;
		int64_t firstGate = 0;
		for( int frame = 0; frame < frames; ++frame )
		{
			s.render( frame, Image() );
			const GaugePlugin::State& st = s.plugin->StateForTest();
			if( frame == 0 )
				firstGate = st.gate;
			int kind = -1, value = -1;
			const bool drawn = s.plugin->ContentForTest( st.gate, kind, value );
			//Every fifth host frame lands on a film frame's boundary exactly,
			//where the film's last bits may round either way.
			const int lo = static_cast< int >( std::floor( 0.4 * frame - 1e-6 ) );
			const int hi = static_cast< int >( std::floor( 0.4 * frame + 1e-6 ) );
			if( !drawn || kind != C_LEADER || value < lo || value > hi || st.gate - firstGate != value )
			{
				++wrong;
				if( firstWrong < 0 )
					firstWrong = frame;
			}
		}
		s.end();
		const bool ok = wrong == 0;
		if( !quiet )
			std::printf( "clock, the countdown: the gate showed leader frame floor( 0.4 n ) on %d of %d host frames, PICTURE START on "
			             "the first%s  %s\n",
			             frames - wrong,
			             frames, firstWrong >= 0 ? ( " (first wrong: host frame " + std::to_string( firstWrong ) + ")" ).c_str() : "",
			             verdict( ok ) );
		failures += ok ? 0 : 1;
	}

	//Repeats.
	{
		char travel[ 32 ];
		std::snprintf( travel, sizeof( travel ), "%.9g", controls::TravelParam( 6.0 ) );
		const Settings st = { { "Mode", "Strip" }, { "Travel", travel }, { "Frames", "Held" }, { "Shutter", "0.5" }, { "Size", "0.6" } };
		const int frames  = 40;
		struct Trace
		{
			std::vector< double > film, strip;
			std::vector< int > settled;
			Image last;
		} trace[ 2 ];
		for( int pass = 0; pass < 2; ++pass )
		{
			Session s( true );
			s.millis  = true;
			s.repeats = pass == 0 ? 1 : 3;
			applyAll( *s.plugin, st );
			if( !s.begin( width, height ) )
				return failures + 1;
			for( int frame = 0; frame < frames; ++frame )
			{
				s.render( frame, buildCard( width, height, frame ) );
				trace[ pass ].film.push_back( s.plugin->StateForTest().film );
				trace[ pass ].strip.push_back( s.plugin->StateForTest().stripFrames );
				trace[ pass ].settled.push_back( s.plugin->ClockScaleForTest() != 0.0 );
			}
			trace[ pass ].last = s.readBackFloat();
			s.end();
		}
		int differ = 0, firstDiffer = -1;
		double worst = 0.0;
		for( int frame = 0; frame < frames; ++frame )
		{
			const double d = std::max( std::fabs( trace[ 1 ].film[ frame ] - trace[ 0 ].film[ frame ] ),
			                           std::fabs( trace[ 1 ].strip[ frame ] - trace[ 0 ].strip[ frame ] ) );
			worst = std::max( worst, d );
			if( d != 0.0 || trace[ 1 ].settled[ frame ] != trace[ 0 ].settled[ frame ] )
			{
				++differ;
				if( firstDiffer < 0 )
					firstDiffer = frame;
			}
		}
		size_t values = 0;
		for( size_t i = 0; i < trace[ 0 ].last.size(); ++i )
			values += trace[ 0 ].last[ i ] != trace[ 1 ].last[ i ];
		const bool ok = differ == 0 && values == 0;
		if( !quiet )
			std::printf( "clock, repeats: each instant drawn 3 times against once, %d instants: the film and the strip differ on %d "
			             "(by up to %.3g frames%s); the last picture differs in %zu of %zu values  %s\n",
			             frames, differ, worst, firstDiffer >= 0 ? ( ", first at instant " + std::to_string( firstDiffer ) ).c_str() : "",
			             values, trace[ 0 ].last.size(), verdict( ok ) );
		failures += ok ? 0 : 1;
	}

	//A stopped host clock: the host's time never moves, so the vote never
	//settles and the film is on the wall.
	{
		Session s( true );
		char travel[ 32 ];
		const float travelParam = controls::TravelParam( 6.0 );
		std::snprintf( travel, sizeof( travel ), "%.9g", travelParam );
		applyAll( *s.plugin, { { "Mode", "Strip" }, { "Travel", travel }, { "Frames", "Live" } } );
		if( !s.begin( width, height ) )
			return failures + 1;
		const int draws = 30;
		double start = 0.0, held = 0.0, end = 0.0;
		for( int draw = 0; draw < draws; ++draw )
		{
			s.plugin->SetWallForTest( Session::kWallOrigin + draw / 60.0 );
			s.plugin->SetTime( Session::kMillisOrigin );
			glBindFramebuffer( GL_FRAMEBUFFER, s.outputFBO );
			glViewport( 0, 0, width, height );
			s.plugin->ProcessOpenGL( &s.process );
			const double strip = s.plugin->StateForTest().stripFrames;
			if( draw == 0 )
				start = strip;
			if( draw == 8 )
				held = strip;
			end = strip;
		}
		s.end();
		const double want = controls::TravelFps( travelParam ) * ( draws - 1 ) / 60.0;
		const bool ok     = held == start && std::fabs( ( end - start ) - want ) <= 1e-9;
		if( !quiet )
			std::printf( "clock, a stopped host clock: the strip held for the 8 repeats (moved %.6f frames), then ran on the wall: "
			             "%.6f frames in %d draws against %.6f  %s\n",
			             held - start, end - start, draws - 1, want, verdict( ok ) );
		failures += ok ? 0 : 1;
	}

	if( !quiet )
		std::printf( "%s\n", failures == 0 ? "clock: Resolume's milliseconds, the hand-over and its repeats move the film by the time that passed"
		                                   : "clock: FAILURES" );
	return failures;
}

//===========================================================================
// --glstate: the GL state the host hands over is the state it gets back --
// after InitGL, after every draw, after DeInitGL -- for both plugins.
//
// Before each call the context is put in a state of the host's choosing;
// after it every difference is counted by name. Two hosts (patchwork's
// `pwtest --state`):
//
//   default  FFGL's default bindings (every texture unit 0, unit 0 active, no
//            program, no vertex array), plus values the plugin has no
//            business touching: a clear colour, the pack and unpack
//            alignments, an odd viewport.
//   dirty    every binding something else -- a 2D texture on units 0 to 7
//            and an array texture on units 0 to 2, unit 2 active, a program,
//            a vertex array, an array buffer, a read framebuffer of its own --
//            with blend (its own function and equation), scissor, depth test
//            and culling on, alpha writes off, and a GL error left pending.
//            FFGL says a host will not do this; the plugin puts it all back
//            anyway, and its picture must be the default host's.
//
// A moving strip of held frames with the shutter open, three frames and then
// two at a new raster, so the ring is allocated and carried across on the
// host's state.
//===========================================================================
GLuint compileHostProgram()
{
	const char* vs = "#version 410 core\nvoid main(){ gl_Position = vec4( 0.0 ); }\n";
	const char* fs = "#version 410 core\nout vec4 c;\nvoid main(){ c = vec4( 1.0 ); }\n";
	const GLuint v = glCreateShader( GL_VERTEX_SHADER );
	glShaderSource( v, 1, &vs, nullptr );
	glCompileShader( v );
	const GLuint f = glCreateShader( GL_FRAGMENT_SHADER );
	glShaderSource( f, 1, &fs, nullptr );
	glCompileShader( f );
	const GLuint program = glCreateProgram();
	glAttachShader( program, v );
	glAttachShader( program, f );
	glLinkProgram( program );
	glDeleteShader( v );
	glDeleteShader( f );
	return program;
}

int runGLState( int width, int height, int /*perturb*/ = 0, bool quiet = false )
{
	constexpr int kUnits = 8, kArrayUnits = 3, kCheckedUnits = 12;
	constexpr GLfloat kClear[ 4 ] = { 0.2f, 0.3f, 0.4f, 0.5f };
	constexpr GLint kPack = 8, kUnpack = 2;
	GLuint hostTextures[ kUnits ] = {}, hostArrays[ kArrayUnits ] = {};
	glGenTextures( kUnits, hostTextures );
	glGenTextures( kArrayUnits, hostArrays );
	for( GLuint t : hostTextures )
	{
		glBindTexture( GL_TEXTURE_2D, t );
		glTexImage2D( GL_TEXTURE_2D, 0, GL_RGBA8, 4, 4, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr );
	}
	glBindTexture( GL_TEXTURE_2D, 0 );
	for( GLuint t : hostArrays )
	{
		glBindTexture( GL_TEXTURE_2D_ARRAY, t );
		glTexImage3D( GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, 4, 4, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr );
	}
	glBindTexture( GL_TEXTURE_2D_ARRAY, 0 );
	const GLuint hostProgram = compileHostProgram();
	GLuint hostArray = 0, hostBuffer = 0, hostReadFBO = 0;
	glGenVertexArrays( 1, &hostArray );
	glGenBuffers( 1, &hostBuffer );
	glGenFramebuffers( 1, &hostReadFBO );

	char travel[ 32 ];
	std::snprintf( travel, sizeof( travel ), "%.9g", controls::TravelParam( 12.0 ) );
	const Settings strip = { { "Mode", "Strip" }, { "Travel", travel }, { "Shutter", "1" }, { "Size", "0.7" } };
	const int w2 = std::max( 32, width / 2 ), h2 = std::max( 18, height / 2 );

	int failures = 0;
	for( bool effect : { true, false } )
	{
		Image pictures[ 2 ];
		for( int h = 0; h < 2; ++h )
		{
			const bool dirty = h == 1;
			std::map< std::string, int > leaks;
			GLuint drawFBO          = 0;
			GLint wantViewport[ 4 ] = {};
			//The host's state before a call. `fbo` is what the host draws into:
			//the HostFBO for a draw, its own framebuffer (dirty) or 0 for a load.
			auto setHost = [ & ]( GLuint fbo, int vx, int vy, int vw, int vh ) {
				while( glGetError() != GL_NO_ERROR )
				{
				}
				if( fbo != 0 && fbo != hostReadFBO )
				{
					glBindFramebuffer( GL_FRAMEBUFFER, fbo );
					glDisable( GL_SCISSOR_TEST );
					glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
					glClearColor( 0.0f, 0.0f, 0.0f, 0.0f );
					glClear( GL_COLOR_BUFFER_BIT );
				}
				drawFBO = fbo;
				wantViewport[ 0 ] = vx;
				wantViewport[ 1 ] = vy;
				wantViewport[ 2 ] = vw;
				wantViewport[ 3 ] = vh;
				glBindFramebuffer( GL_DRAW_FRAMEBUFFER, fbo );
				glBindFramebuffer( GL_READ_FRAMEBUFFER, dirty ? hostReadFBO : fbo );
				glViewport( vx, vy, vw, vh );
				glClearColor( kClear[ 0 ], kClear[ 1 ], kClear[ 2 ], kClear[ 3 ] );
				glPixelStorei( GL_PACK_ALIGNMENT, kPack );
				glPixelStorei( GL_UNPACK_ALIGNMENT, kUnpack );
				for( int unit = kCheckedUnits - 1; unit >= 0; --unit )
				{
					glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
					glBindTexture( GL_TEXTURE_2D, dirty && unit < kUnits ? hostTextures[ unit ] : 0 );
					glBindTexture( GL_TEXTURE_2D_ARRAY, dirty && unit < kArrayUnits ? hostArrays[ unit ] : 0 );
				}
				glActiveTexture( dirty ? GL_TEXTURE2 : GL_TEXTURE0 );
				glUseProgram( dirty ? hostProgram : 0 );
				glBindVertexArray( dirty ? hostArray : 0 );
				glBindBuffer( GL_ARRAY_BUFFER, dirty ? hostBuffer : 0 );
				if( dirty )
				{
					glEnable( GL_BLEND );
					glBlendFuncSeparate( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ZERO );
					glBlendEquationSeparate( GL_FUNC_REVERSE_SUBTRACT, GL_MAX );
					glEnable( GL_SCISSOR_TEST );
					glScissor( 0, 0, 16, 16 );
					glEnable( GL_DEPTH_TEST );
					glEnable( GL_CULL_FACE );
					glCullFace( GL_FRONT_AND_BACK );
					glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE );
					glEnable( static_cast< GLenum >( 0xFFFF ) );//a GL error the host has not read yet
				}
				else
				{
					glDisable( GL_BLEND );
					glBlendFuncSeparate( GL_ONE, GL_ZERO, GL_ONE, GL_ZERO );
					glBlendEquationSeparate( GL_FUNC_ADD, GL_FUNC_ADD );
					glDisable( GL_SCISSOR_TEST );
					glDisable( GL_DEPTH_TEST );
					glDisable( GL_CULL_FACE );
					glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
				}
			};
			auto compare = [ & ]( const std::string& call ) {
				GLint v = 0, v2 = 0;
				auto leak = [ & ]( bool changed, const std::string& what ) {
					if( changed )
						++leaks[ call + " " + what ];
				};
				//An error pending now is the plugin's -- except on the dirty
				//host, which left one of its own.
				if( !dirty )
					leak( glGetError() != GL_NO_ERROR, "GL error" );
				glGetIntegerv( GL_DRAW_FRAMEBUFFER_BINDING, &v );
				leak( static_cast< GLuint >( v ) != drawFBO, "draw framebuffer" );
				glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING, &v );
				leak( static_cast< GLuint >( v ) != ( dirty ? hostReadFBO : drawFBO ), "read framebuffer" );
				GLint viewport[ 4 ] = {};
				glGetIntegerv( GL_VIEWPORT, viewport );
				leak( std::memcmp( viewport, wantViewport, sizeof( viewport ) ) != 0, "viewport" );
				GLfloat clear[ 4 ] = {};
				glGetFloatv( GL_COLOR_CLEAR_VALUE, clear );
				leak( std::memcmp( clear, kClear, sizeof( clear ) ) != 0, "clear colour" );
				glGetIntegerv( GL_PACK_ALIGNMENT, &v );
				leak( v != kPack, "pack alignment" );
				glGetIntegerv( GL_UNPACK_ALIGNMENT, &v );
				leak( v != kUnpack, "unpack alignment" );
				leak( glIsEnabled( GL_BLEND ) != ( dirty ? GL_TRUE : GL_FALSE ), "blend" );
				glGetIntegerv( GL_BLEND_SRC_RGB, &v );
				glGetIntegerv( GL_BLEND_DST_ALPHA, &v2 );
				leak( v != ( dirty ? GL_SRC_ALPHA : GL_ONE ) || v2 != GL_ZERO, "blend function" );
				glGetIntegerv( GL_BLEND_EQUATION_RGB, &v );
				glGetIntegerv( GL_BLEND_EQUATION_ALPHA, &v2 );
				leak( v != ( dirty ? GL_FUNC_REVERSE_SUBTRACT : GL_FUNC_ADD ) || v2 != ( dirty ? GL_MAX : GL_FUNC_ADD ), "blend equation" );
				leak( glIsEnabled( GL_SCISSOR_TEST ) != ( dirty ? GL_TRUE : GL_FALSE ), "scissor" );
				leak( glIsEnabled( GL_DEPTH_TEST ) != ( dirty ? GL_TRUE : GL_FALSE ), "depth test" );
				leak( glIsEnabled( GL_CULL_FACE ) != ( dirty ? GL_TRUE : GL_FALSE ), "cull face" );
				GLboolean mask[ 4 ] = {};
				glGetBooleanv( GL_COLOR_WRITEMASK, mask );
				leak( !mask[ 0 ] || !mask[ 1 ] || !mask[ 2 ] || mask[ 3 ] != ( dirty ? GL_FALSE : GL_TRUE ), "colour mask" );
				glGetIntegerv( GL_CURRENT_PROGRAM, &v );
				leak( static_cast< GLuint >( v ) != ( dirty ? hostProgram : 0u ), "program" );
				glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &v );
				leak( static_cast< GLuint >( v ) != ( dirty ? hostArray : 0u ), "vertex array" );
				glGetIntegerv( GL_ARRAY_BUFFER_BINDING, &v );
				leak( static_cast< GLuint >( v ) != ( dirty ? hostBuffer : 0u ), "array buffer" );
				glGetIntegerv( GL_ACTIVE_TEXTURE, &v );
				leak( v != static_cast< GLint >( dirty ? GL_TEXTURE2 : GL_TEXTURE0 ), "active unit" );
				for( int unit = 0; unit < kCheckedUnits; ++unit )
				{
					glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
					glGetIntegerv( GL_TEXTURE_BINDING_2D, &v );
					glGetIntegerv( GL_TEXTURE_BINDING_2D_ARRAY, &v2 );
					leak( static_cast< GLuint >( v ) != ( dirty && unit < kUnits ? hostTextures[ unit ] : 0u ),
					      "texture on unit " + std::to_string( unit ) );
					leak( static_cast< GLuint >( v2 ) != ( dirty && unit < kArrayUnits ? hostArrays[ unit ] : 0u ),
					      "array texture on unit " + std::to_string( unit ) );
				}
				glActiveTexture( dirty ? GL_TEXTURE2 : GL_TEXTURE0 );
			};

			Session s( effect );
			if( !applyAll( *s.plugin, strip ) || ( effect && !applyAll( *s.plugin, { { "Frames", "Held" } } ) ) )
				return failures + 1;
			s.width  = width;
			s.height = height;
			FFGLViewportStruct viewport = {};
			viewport.width              = static_cast< FFUInt32 >( width );
			viewport.height             = static_cast< FFUInt32 >( height );
			setHost( dirty ? hostReadFBO : 0, 3, 4, 50, 60 );
			if( s.plugin->InitGL( &viewport ) != FF_SUCCESS )
				return failures + 1;
			compare( "InitGL:" );
			//The harness's own setup, on FFGL's defaults.
			glBindFramebuffer( GL_FRAMEBUFFER, 0 );
			glDisable( GL_BLEND );
			glDisable( GL_SCISSOR_TEST );
			glDisable( GL_DEPTH_TEST );
			glDisable( GL_CULL_FACE );
			glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
			glUseProgram( 0 );
			glBindVertexArray( 0 );
			glPixelStorei( GL_UNPACK_ALIGNMENT, 4 );
			glActiveTexture( GL_TEXTURE0 );
			s.makeTargets();
			for( int frame = 0; frame < 5; ++frame )
			{
				if( frame == 3 )
				{
					s.dropTargets();
					s.width  = w2;
					s.height = h2;
					s.makeTargets();
				}
				if( effect )
					s.upload( buildCard( s.width, s.height, frame ) );
				setHost( s.outputFBO, 7, 5, s.width - 14, s.height - 10 );
				s.plugin->SetClockScaleForTest( 1.0 );
				s.plugin->SetTime( frame / 60.0 );
				s.plugin->SetTransportForTest( 120.0, 0.0 );
				if( s.plugin->ProcessOpenGL( &s.process ) != FF_SUCCESS )
					return failures + 1;
				compare( "a draw:" );
			}
			glDisable( GL_SCISSOR_TEST );
			glPixelStorei( GL_PACK_ALIGNMENT, 1 );
			pictures[ h ] = s.readBackFloat();
			setHost( dirty ? hostReadFBO : 0, 3, 4, 50, 60 );
			s.plugin->DeInitGL();
			compare( "DeInitGL:" );
			//Back to FFGL's defaults for the harness's own teardown.
			glBindFramebuffer( GL_FRAMEBUFFER, 0 );
			glDisable( GL_BLEND );
			glDisable( GL_SCISSOR_TEST );
			glDisable( GL_DEPTH_TEST );
			glDisable( GL_CULL_FACE );
			glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
			glUseProgram( 0 );
			glBindVertexArray( 0 );
			glBindBuffer( GL_ARRAY_BUFFER, 0 );
			glPixelStorei( GL_PACK_ALIGNMENT, 1 );
			glPixelStorei( GL_UNPACK_ALIGNMENT, 4 );
			for( int unit = kCheckedUnits - 1; unit >= 0; --unit )
			{
				glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
				glBindTexture( GL_TEXTURE_2D, 0 );
				glBindTexture( GL_TEXTURE_2D_ARRAY, 0 );
			}
			s.dropTargets();
			while( glGetError() != GL_NO_ERROR )
			{
			}

			int total = 0;
			std::string named;
			for( const auto& entry : leaks )
			{
				total += entry.second;
				named += " " + entry.first + " x" + std::to_string( entry.second ) + ";";
			}
			int valuesOff = 0;
			if( dirty )
				for( size_t i = 0; i < pictures[ 0 ].size() && i < pictures[ 1 ].size(); ++i )
					valuesOff += pictures[ 1 ][ i ] != pictures[ 0 ][ i ];
			const bool samePicture = !dirty || ( pictures[ 1 ].size() == pictures[ 0 ].size() && valuesOff == 0 );
			const bool ok          = total == 0 && samePicture;
			if( !quiet )
				std::printf( "glstate, the %s, %s host: InitGL, 5 draws (a new raster at the 4th) and DeInitGL: %d left changed%s; picture %s  %s\n",
				             effect ? "effect" : "source", dirty ? "dirty  " : "default", total, named.empty() ? " (none)" : named.c_str(),
				             !dirty ? "(the reference)"
				                    : samePicture ? "the default host's"
				                                  : ( "DIFFERENT from the default host's (" + std::to_string( valuesOff ) + " values)" ).c_str(),
				             verdict( ok ) );
			failures += ok ? 0 : 1;
		}
	}
	glDeleteTextures( kUnits, hostTextures );
	glDeleteTextures( kArrayUnits, hostArrays );
	glDeleteProgram( hostProgram );
	glDeleteVertexArrays( 1, &hostArray );
	glDeleteBuffers( 1, &hostBuffer );
	glDeleteFramebuffers( 1, &hostReadFBO );
	if( !quiet )
		std::printf( "%s\n", failures == 0 ? "glstate: both plugins hand the host back the GL state it handed over" : "glstate: FAILURES" );
	return failures;
}

//===========================================================================
// --construct: the first constructor takes microseconds and touches no disk.
//
// Arena 7.29 constructs one instance on a thread while it deinitialises
// another, and the SDK's prototype is deleted mid-instantiateGL when a
// constructor is slow. The log folder is pointed at a path that does not
// exist and has a quote in it (the shell the old diag::init ran broke on
// one); after the FIRST constructor in the process -- each plugin's -- it must
// still not exist, and after InitGL it must hold the log. The time is held to
// 1 ms: microseconds claimed, a thousand allowed on a loaded machine; the
// shell cost several. The first InitGL is timed too, for the record (it
// builds the leader's distance-field atlas, once a process).
//
// Must be the first GaugePlugin this process makes: run it on its own.
//===========================================================================
bool pathExists( const std::string& path )
{
	struct stat st;
	return ::stat( path.c_str(), &st ) == 0;
}

int runConstruct( int /*width*/, int /*height*/, int /*perturb*/ = 0, bool quiet = false )
{
	char base[] = "/tmp/gutest-construct-XXXXXX";
	if( ::mkdtemp( base ) == nullptr )
	{
		std::printf( "construct: could not make a temporary folder  FAILED\n" );
		return 1;
	}
	const std::string parent = std::string( base ) + "/it's logs";
	const std::string logDir = parent + "/gauge";
	::setenv( "GAUGE_LOG_DIR", logDir.c_str(), 1 );

	//Both plugins' constructors before any InitGL: in Resolume each is the
	//first of its own bundle.
	int failures = 0;
	double us[ 2 ] = {};
	bool untouched[ 2 ] = {};
	GaugePlugin* plugins[ 2 ] = {};
	for( int k = 0; k < 2; ++k )
	{
		const auto start = std::chrono::steady_clock::now();
		plugins[ k ]     = new GaugePlugin( k == 0 );
		us[ k ]          = std::chrono::duration< double, std::micro >( std::chrono::steady_clock::now() - start ).count();
		untouched[ k ]   = !pathExists( parent );
	}
	FFGLViewportStruct viewport = {};
	viewport.width              = 64;
	viewport.height             = 36;
	const auto i0               = std::chrono::steady_clock::now();
	const bool initialised      = plugins[ 0 ]->InitGL( &viewport ) == FF_SUCCESS;
	const double initMs         = std::chrono::duration< double, std::milli >( std::chrono::steady_clock::now() - i0 ).count();
	std::vector< std::string > made;
	if( DIR* dir = ::opendir( logDir.c_str() ) )
	{
		while( const dirent* entry = ::readdir( dir ) )
			if( std::strncmp( entry->d_name, "gauge.", 6 ) == 0 )
				made.push_back( logDir + "/" + entry->d_name );
		::closedir( dir );
	}
	plugins[ 0 ]->DeInitGL();
	for( GaugePlugin* p : plugins )
		delete p;
	::unsetenv( "GAUGE_LOG_DIR" );
	for( const std::string& file : made )
		::unlink( file.c_str() );
	::rmdir( logDir.c_str() );
	::rmdir( parent.c_str() );
	::rmdir( base );

	for( int k = 0; k < 2; ++k )
	{
		const bool ok = us[ k ] < 1000.0 && untouched[ k ];
		if( !quiet )
			std::printf( "construct, the %s: its first constructor took %.0f us (bound 1000); a log folder with a quote in its path %s  %s\n",
			             k == 0 ? "effect" : "source", us[ k ], untouched[ k ] ? "untouched" : "CREATED", verdict( ok ) );
		failures += ok ? 0 : 1;
	}
	const bool logged = initialised && !made.empty();
	if( !quiet )
		std::printf( "construct: InitGL %s (the first took %.1f ms, the leader's atlas included); the log %s there  %s\n",
		             initialised ? "succeeded" : "FAILED", initMs, made.empty() ? "is NOT" : "is", verdict( logged ) );
	failures += logged ? 0 : 1;
	if( !quiet )
		std::printf( "%s\n", failures == 0 ? "construct: the constructors take microseconds and touch no disk; the log arrives at InitGL"
		                                    : "construct: FAILURES" );
	return failures;
}
