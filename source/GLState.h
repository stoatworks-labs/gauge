#pragma once

#include <FFGLSDK.h>

namespace gauge
{
/**
	Everything of the host's that Gauge touches, put back as it was: the
	fleet's `HostGLState`, saved on the way into InitGL, ProcessOpenGL and
	DeInitGL and restored on every way out (patchwork's, with seven units).

	Why it is needed here. Every `ffglex::Scoped*` helper resets to 0 on exit
	rather than restoring, and the composite binds SEVEN units through
	interleaved scoped pairs, which only unwind right for two: unit 6 was
	cleared, unit 0 made active, and units 1 to 5 were "cleared" on unit 0, so
	the held array, the content table, the spectrum, the font, the atlas and
	the metrics stayed bound in the host's context -- deleted textures, after
	DeInitGL. The draw also left no program, no vertex array and no array
	buffer, the held ring's clear colour (opaque black) as the host's, and
	both framebuffers on the HostFBO; loading left the unpack alignment at 1
	(the font upload's), no texture on the active unit and no vertex array or
	array buffer (the quad's scoped bindings). All measured by
	`gutest --glstate`, on a host with its own of everything bound.

	While drawing, blend, depth, scissor and cull are off, colour writes are on
	and there is no unpack buffer: FFGL promises a default state, and these
	would silently blend, clip, blank or redirect a pass if a host broke the
	promise (a host's unpack buffer would turn the null pointer the held ring
	is allocated from into an offset into it).

	ProcessOpenGL has early returns -- a ring that would not allocate -- and
	every one of them has to put the state back, which is why this is a scope
	and not two calls.
*/
struct HostGLState
{
	/// The composite binds units 0 to 6 (the clip, the held array, the content
	/// table, the spectrum, the font, the atlas, the metrics); the held ring's
	/// array goes on unit 0 when it is allocated or carried across.
	static constexpr int kUnits = 7;

	GLint viewport[ 4 ]       = {};
	GLfloat clearColour[ 4 ]  = {};
	GLboolean colourMask[ 4 ] = { GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE };
	GLboolean blend = GL_FALSE, depthTest = GL_FALSE, cullFace = GL_FALSE, scissorTest = GL_FALSE;
	GLint blendSrcRGB = 0, blendDstRGB = 0, blendSrcAlpha = 0, blendDstAlpha = 0, blendEqRGB = 0, blendEqAlpha = 0;
	GLint program = 0, vertexArray = 0, arrayBuffer = 0, unpackBuffer = 0;
	GLint drawFramebuffer = 0, readFramebuffer = 0;
	GLint unpackAlignment = 4;
	GLint activeTexture   = GL_TEXTURE0;
	GLint textures[ kUnits ]      = {};
	GLint arrayTextures[ kUnits ] = {};

	HostGLState()
	{
		glGetIntegerv( GL_VIEWPORT, viewport );
		glGetFloatv( GL_COLOR_CLEAR_VALUE, clearColour );
		glGetBooleanv( GL_COLOR_WRITEMASK, colourMask );
		blend       = glIsEnabled( GL_BLEND );
		depthTest   = glIsEnabled( GL_DEPTH_TEST );
		cullFace    = glIsEnabled( GL_CULL_FACE );
		scissorTest = glIsEnabled( GL_SCISSOR_TEST );
		glGetIntegerv( GL_BLEND_SRC_RGB, &blendSrcRGB );
		glGetIntegerv( GL_BLEND_DST_RGB, &blendDstRGB );
		glGetIntegerv( GL_BLEND_SRC_ALPHA, &blendSrcAlpha );
		glGetIntegerv( GL_BLEND_DST_ALPHA, &blendDstAlpha );
		glGetIntegerv( GL_BLEND_EQUATION_RGB, &blendEqRGB );
		glGetIntegerv( GL_BLEND_EQUATION_ALPHA, &blendEqAlpha );
		glGetIntegerv( GL_CURRENT_PROGRAM, &program );
		glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &vertexArray );
		glGetIntegerv( GL_ARRAY_BUFFER_BINDING, &arrayBuffer );
		glGetIntegerv( GL_PIXEL_UNPACK_BUFFER_BINDING, &unpackBuffer );
		glGetIntegerv( GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer );
		glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer );
		glGetIntegerv( GL_UNPACK_ALIGNMENT, &unpackAlignment );
		glGetIntegerv( GL_ACTIVE_TEXTURE, &activeTexture );
		for( int unit = 0; unit < kUnits; ++unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glGetIntegerv( GL_TEXTURE_BINDING_2D, &textures[ unit ] );
			glGetIntegerv( GL_TEXTURE_BINDING_2D_ARRAY, &arrayTextures[ unit ] );
		}
		glActiveTexture( GL_TEXTURE0 );

		glDisable( GL_BLEND );
		glDisable( GL_DEPTH_TEST );
		glDisable( GL_CULL_FACE );
		glDisable( GL_SCISSOR_TEST );
		glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
		//The held ring is glTexImage3D from a null pointer: with a host's unpack
		//buffer bound that is an offset into it.
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, 0 );
		glPixelStorei( GL_UNPACK_ALIGNMENT, 4 );
	}

	~HostGLState()
	{
		for( int unit = kUnits - 1; unit >= 0; --unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glBindTexture( GL_TEXTURE_2D, static_cast< GLuint >( textures[ unit ] ) );
			glBindTexture( GL_TEXTURE_2D_ARRAY, static_cast< GLuint >( arrayTextures[ unit ] ) );
		}
		glActiveTexture( static_cast< GLenum >( activeTexture ) );
		glUseProgram( static_cast< GLuint >( program ) );
		glBindVertexArray( static_cast< GLuint >( vertexArray ) );
		glBindBuffer( GL_ARRAY_BUFFER, static_cast< GLuint >( arrayBuffer ) );
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, static_cast< GLuint >( unpackBuffer ) );
		glBindFramebuffer( GL_DRAW_FRAMEBUFFER, static_cast< GLuint >( drawFramebuffer ) );
		glBindFramebuffer( GL_READ_FRAMEBUFFER, static_cast< GLuint >( readFramebuffer ) );
		glPixelStorei( GL_UNPACK_ALIGNMENT, unpackAlignment );
		glViewport( viewport[ 0 ], viewport[ 1 ], viewport[ 2 ], viewport[ 3 ] );
		glClearColor( clearColour[ 0 ], clearColour[ 1 ], clearColour[ 2 ], clearColour[ 3 ] );
		glColorMask( colourMask[ 0 ], colourMask[ 1 ], colourMask[ 2 ], colourMask[ 3 ] );
		glBlendFuncSeparate( static_cast< GLenum >( blendSrcRGB ), static_cast< GLenum >( blendDstRGB ),
		                     static_cast< GLenum >( blendSrcAlpha ), static_cast< GLenum >( blendDstAlpha ) );
		glBlendEquationSeparate( static_cast< GLenum >( blendEqRGB ), static_cast< GLenum >( blendEqAlpha ) );
		set( GL_BLEND, blend );
		set( GL_DEPTH_TEST, depthTest );
		set( GL_CULL_FACE, cullFace );
		set( GL_SCISSOR_TEST, scissorTest );
	}

	HostGLState( const HostGLState& )            = delete;
	HostGLState& operator=( const HostGLState& ) = delete;

private:
	static void set( GLenum cap, GLboolean on )
	{
		if( on )
			glEnable( cap );
		else
			glDisable( cap );
	}
};

/// Bind `texture` to `target` on `unit` by hand. The composite binds seven
/// units, far past what interleaved scoped bindings unwind; HostGLState puts
/// the host's back afterwards.
inline void bindUnit( int unit, GLenum target, GLuint texture )
{
	glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
	glBindTexture( target, texture );
}

} // namespace gauge
