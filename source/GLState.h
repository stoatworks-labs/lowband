#pragma once

#include <FFGLSDK.h>

namespace lowband
{
/**
	The host's GL state, saved on the way into a GL entry point and put back
	on the way out, by whichever return. The fleet's guard (colourunder's, by
	way of slowscan and flyback), sized to what this plugin touches.

	Resolume renders the rest of the composition with whatever context it gets
	back, and every `ffglex::Scoped*` binding resets to 0 on exit rather than
	to what the host had. Measured on 0.1.0 (`lbtest --glstate`, a host with
	its own of everything bound): a draw left the host with no program and no
	vertex array, texture units 0 and 1 unbound and the active unit moved to
	0, the read framebuffer moved to the host's draw one, and -- on a frame
	that (re)allocates a buffer: the first, a change of Standard -- a clear
	colour of transparent black. InitGL (the shaders and the quad's buffers)
	left no vertex array and no array buffer. None of that shows in an
	offline harness that sets its own state before every frame.

	The other way round as well: blending, depth, scissor and culling are off
	for the passes, and every channel is written. With the host's blend,
	scissor and colour mask left on, 0.1.0's picture differed from a clean
	context's in three values of four (by up to 0.75), and with a pixel-unpack
	buffer bound every draw failed with a GL error. The pixel-store state the
	read-back and the upload assume (no pixel buffer bound, rows tight from
	the first texel) is set here too; `ClientTransfer` in Lowband.cpp sets it
	again round each transfer.

	`lbtest --glstate` dirties all of it, draws, and compares.
*/
class HostGLState
{
public:
	HostGLState()
	{
		glGetIntegerv( GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer );
		glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer );
		glGetIntegerv( GL_VIEWPORT, viewport );
		glGetFloatv( GL_COLOR_CLEAR_VALUE, clearColour );
		glGetBooleanv( GL_COLOR_WRITEMASK, colourMask );
		blend       = glIsEnabled( GL_BLEND );
		depthTest   = glIsEnabled( GL_DEPTH_TEST );
		scissorTest = glIsEnabled( GL_SCISSOR_TEST );
		cullFace    = glIsEnabled( GL_CULL_FACE );
		glGetIntegerv( GL_CURRENT_PROGRAM, &program );
		glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &vertexArray );
		glGetIntegerv( GL_ARRAY_BUFFER_BINDING, &arrayBuffer );
		glGetIntegerv( GL_ACTIVE_TEXTURE, &activeTexture );
		for( int unit = 0; unit < kUnits; ++unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glGetIntegerv( GL_TEXTURE_BINDING_2D, &texture2D[ unit ] );
		}
		glActiveTexture( GL_TEXTURE0 );
		glGetIntegerv( GL_PIXEL_PACK_BUFFER_BINDING, &packBuffer );
		glGetIntegerv( GL_PIXEL_UNPACK_BUFFER_BINDING, &unpackBuffer );
		for( int i = 0; i < kStores; ++i )
			glGetIntegerv( kStore[ i ], &store[ i ] );

		glDisable( GL_BLEND );
		glDisable( GL_DEPTH_TEST );
		glDisable( GL_SCISSOR_TEST );
		glDisable( GL_CULL_FACE );
		glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
		glBindBuffer( GL_PIXEL_PACK_BUFFER, 0 );
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, 0 );
		//Row length and skips to 0. The alignments stay the host's: every
		//row this plugin moves is a whole number of RGBA32F texels.
		for( int i = 2; i < kStores; ++i )
			glPixelStorei( kStore[ i ], 0 );
	}

	~HostGLState()
	{
		glBindFramebuffer( GL_DRAW_FRAMEBUFFER, static_cast< GLuint >( drawFramebuffer ) );
		glBindFramebuffer( GL_READ_FRAMEBUFFER, static_cast< GLuint >( readFramebuffer ) );
		glViewport( viewport[ 0 ], viewport[ 1 ], viewport[ 2 ], viewport[ 3 ] );
		glClearColor( clearColour[ 0 ], clearColour[ 1 ], clearColour[ 2 ], clearColour[ 3 ] );
		glColorMask( colourMask[ 0 ], colourMask[ 1 ], colourMask[ 2 ], colourMask[ 3 ] );
		enable( GL_BLEND, blend );
		enable( GL_DEPTH_TEST, depthTest );
		enable( GL_SCISSOR_TEST, scissorTest );
		enable( GL_CULL_FACE, cullFace );
		glUseProgram( static_cast< GLuint >( program ) );
		glBindVertexArray( static_cast< GLuint >( vertexArray ) );
		glBindBuffer( GL_ARRAY_BUFFER, static_cast< GLuint >( arrayBuffer ) );
		for( int unit = kUnits - 1; unit >= 0; --unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glBindTexture( GL_TEXTURE_2D, static_cast< GLuint >( texture2D[ unit ] ) );
		}
		glActiveTexture( static_cast< GLenum >( activeTexture ) );
		glBindBuffer( GL_PIXEL_PACK_BUFFER, static_cast< GLuint >( packBuffer ) );
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, static_cast< GLuint >( unpackBuffer ) );
		for( int i = 0; i < kStores; ++i )
			glPixelStorei( kStore[ i ], store[ i ] );
	}

	HostGLState( const HostGLState& ) = delete;
	HostGLState& operator=( const HostGLState& ) = delete;

private:
	static void enable( GLenum cap, GLboolean on )
	{
		if( on )
			glEnable( cap );
		else
			glDisable( cap );
	}

	/// The units the passes bind: the intake's one (the picture) and the
	/// display's two (the deck's lines, the picture).
	static constexpr int kUnits = 2;
	/// The pixel-store state a read-back or an upload depends on. The two
	/// alignments first: they are not changed on the way in.
	static constexpr int kStores = 8;
	static constexpr GLenum kStore[ kStores ] = {
		GL_PACK_ALIGNMENT, GL_UNPACK_ALIGNMENT,
		GL_PACK_ROW_LENGTH, GL_PACK_SKIP_ROWS, GL_PACK_SKIP_PIXELS,
		GL_UNPACK_ROW_LENGTH, GL_UNPACK_SKIP_ROWS, GL_UNPACK_SKIP_PIXELS,
	};

	GLint drawFramebuffer     = 0;
	GLint readFramebuffer     = 0;
	GLint viewport[ 4 ]       = {};
	GLfloat clearColour[ 4 ]  = {};
	GLboolean colourMask[ 4 ] = { GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE };
	GLboolean blend           = GL_FALSE;
	GLboolean depthTest       = GL_FALSE;
	GLboolean scissorTest     = GL_FALSE;
	GLboolean cullFace        = GL_FALSE;
	GLint program             = 0;
	GLint vertexArray         = 0;
	GLint arrayBuffer         = 0;
	GLint activeTexture       = GL_TEXTURE0;
	GLint texture2D[ kUnits ] = {};
	GLint packBuffer          = 0;
	GLint unpackBuffer        = 0;
	GLint store[ kStores ]    = {};
};

} // namespace lowband
