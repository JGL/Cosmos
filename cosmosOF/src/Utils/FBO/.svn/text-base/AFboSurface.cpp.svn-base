/*
*  AFboSurface.cpp
*  SDL OpenGL Template
*
*  Created by Andreas Muller on 15/11/2007.
*  Copyright 2007 Nanika. All rights reserved.
*
*/

#include "AFboSurface.h"

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
AFboSurface::AFboSurface()
{

}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
AFboSurface::~AFboSurface()
{

}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::init( int _desiredWidth, int _desiredHeight, bool _doPowerOfTwo )
{
	init( _desiredWidth, _desiredHeight, _doPowerOfTwo, false, GL_LINEAR );	
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::init( int _desiredWidth, int _desiredHeight, bool _doPowerOfTwo, bool _needsDepth, GLenum _filtering )
{

	depthMode = GL_DEPTH_COMPONENT24;
	wrapMode = GL_CLAMP;
	internalFormat = GL_RGB8;

	desiredWidth  = _desiredWidth;
	desiredHeight = _desiredHeight;

	currentWidth  = desiredWidth;
	currentHeight = desiredHeight;	
	
	ratio = (float)desiredWidth/(float)desiredHeight;

	if( _doPowerOfTwo )
	{
		textureWidth  = ceilPowerOf2(desiredWidth);
		textureHeight = ceilPowerOf2(desiredHeight);
	}
	else 
	{
		textureWidth  = desiredWidth;
		textureHeight = desiredHeight;		
	}

	usedFracW = (float)desiredWidth / (float)textureWidth;
	usedFracH = (float)desiredHeight / (float)textureHeight;

	currUsedFracW = usedFracW;
	currUsedFracH = usedFracH;
	
	//cout << textureWidth << ", " << textureHeight << endl;


	// setup texture
	glGenTextures( 1, &texID );
CheckErrorsGL("AFboSurface:: glGenTextures.");

	glBindTexture(GL_TEXTURE_2D, texID );
CheckErrorsGL("AFboSurface:: glBindTexture.");

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, _filtering);
CheckErrorsGL("AFboSurface:: glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER.");

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, _filtering);
CheckErrorsGL("AFboSurface:: glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER.");

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
CheckErrorsGL("AFboSurface:: glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S.");

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
CheckErrorsGL("AFboSurface:: glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T.");

	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, textureWidth, textureHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
CheckErrorsGL("AFboSurface:: glTexImage2D.");

	//CheckErrorsGL("AFboSurface:: new FramebufferObject().");
	// setup fbo
	fbo = new FramebufferObject();
	CheckErrorsGL("AFboSurface:: AFTER new FramebufferObject().");

	fbo->Bind(); // Bind framebuffer object.
	CheckErrorsGL("BEGIN : Configuring a AFboSurface FBO.");
	fbo->AttachTexture( GL_TEXTURE_2D, texID ); // Attach texture to framebuffer color buffer

	if( _needsDepth )
	{
		depthRenderBuffer = new Renderbuffer();
	CheckErrorsGL("AFTER : depthRenderBuffer = new Renderbuffer().");

		depthRenderBuffer->Set( depthMode, textureWidth, textureHeight );
	CheckErrorsGL("AFTER : depthRenderBuffer->Set( depthMode, textureWidth, textureHeight");

		fbo->AttachRenderBuffer( depthRenderBuffer->GetId(), GL_DEPTH_ATTACHMENT_EXT );	
	CheckErrorsGL("AFTER : fbo->AttachRenderBuffer( depthRenderBuffer->GetId(), GL_DEPTH_ATTACHMENT_EXT");

	}

	CheckErrorsGL("END : Configuring a AFboSurface FBO.");

	bool wasValid = fbo->IsValid(); // Validate the canvasFbo after attaching textures and render buffers
	if( !wasValid ) cout << "** AFboSurface:: fbo was NOT valid **" << endl;

	FramebufferObject::Disable();

	
	TEX_FBO_SQUARE_LIST = glGenLists(1);
	
	setDrawingResolutionFrac( 1.0f );
	
	/*
	glNewList( TEX_FBO_SQUARE_LIST, GL_COMPILE );
		glBegin( GL_QUADS );
			glTexCoord2f(0.0f,			0.0f);			glVertex2f(  0.0f,  1.0f );	
			glTexCoord2f(0.0f,			currUsedFracH);	glVertex2f(  0.0f,  0.0f );			
			glTexCoord2f(currUsedFracW, currUsedFracH); glVertex2f(  1.0f,  0.0f );	
			glTexCoord2f(currUsedFracW, 0.0f);			glVertex2f(  1.0f,  1.0f );
		glEnd();
	glEndList();
	 */
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets the resolution that we operate at to a fraction of the originally requested resolution
//
void AFboSurface::setDrawingResolutionFrac( float _frac )
{
	//cout << "AFboSurface::setDrawingResolutionFrac frac: " << _frac << endl;
	
	int _tmpWidth  = (int) ( (float)desiredWidth  * _frac );
	int _tmpHeight = (int) ( (float)desiredHeight * _frac );	
	
	setDrawingResolution( _tmpWidth, _tmpHeight );
}


// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setDrawingResolution( int _w, int _h )
{
	currentWidth  = _w;
	currentHeight = _h;	
	
	//cout << "AFboSurface::setDrawingResolution currentWidth: " << currentWidth << "	currentHeight: " << currentHeight << endl;
	
	currUsedFracW = (float)currentWidth / (float)textureWidth;
	currUsedFracH = (float)currentHeight / (float)textureHeight;	
	
	glDeleteLists( TEX_FBO_SQUARE_LIST, 1 );
	
	TEX_FBO_SQUARE_LIST = glGenLists(1);
	glNewList( TEX_FBO_SQUARE_LIST, GL_COMPILE );
		glBegin( GL_QUADS );
			glTexCoord2f(0.0f,			0.0f);			glVertex2f(  0.0f,  1.0f );	
			glTexCoord2f(0.0f,			currUsedFracH);	glVertex2f(  0.0f,  0.0f );			
			glTexCoord2f(currUsedFracW, currUsedFracH); glVertex2f(  1.0f,  0.0f );	
			glTexCoord2f(currUsedFracW, 0.0f);			glVertex2f(  1.0f,  1.0f );
		glEnd();
	glEndList();	
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// this is misleading as it binds and unbinds the texture rather than the FBO
//
void AFboSurface::bindDrawUnbind( float _x, float _y, float _w, float _h )
{
	glEnable( GL_TEXTURE_2D );

		glBindTexture( GL_TEXTURE_2D, texID );

		glPushMatrix();
			glTranslatef( _x, _y, 0.0f );
			glScalef( _w, _h, 1.0f );
			glCallList( TEX_FBO_SQUARE_LIST );
		glPopMatrix();

	glDisable( GL_TEXTURE_2D );
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::bindForDrawing()
{
	bindForDrawing( true );
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::bindForDrawing( bool _clear )
{
	setViewPort( currentWidth, currentHeight );
	setupScreen2D( currentWidth, currentHeight );
	fbo->Bind();

	//glDrawBuffer( GL_COLOR_ATTACHMENT0_EXT );

	if( _clear ) glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::unBindForDrawing()
{
	FramebufferObject::Disable(); // Disable fbo rendering; Render to the window
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setupScreen2D( int _width, int _height )
{
	// Change to the projection matrix and set our viewing volume.
	glMatrixMode( GL_PROJECTION );
	glLoadIdentity();

	gluOrtho2D(0, _width, _height,0);

	// We don't want to modify the projection matrix. 
	glMatrixMode( GL_MODELVIEW );
	glLoadIdentity();
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setupScreen2D()
{
	setupScreen2D( currentWidth, currentHeight );
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setupScreen3D( float _fov, float _nearPlane, float _farPlane )
{
	// Change to the projection matrix and set our viewing volume.
	glMatrixMode( GL_PROJECTION );
	glLoadIdentity();

	gluPerspective( _fov, ratio, _nearPlane, _farPlane );

	// We don't want to modify the projection matrix.
	glMatrixMode( GL_MODELVIEW );
	glLoadIdentity();
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setupScreen3D( void )
{
	setupScreen3D( 60.0f, 1.0f, 1024.0f );
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setViewPort( int _width, int _height )
{
	glViewport( 0, 0, _width, _height );
	glMatrixMode( GL_PROJECTION );
	glLoadIdentity( );
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setDesiredDepthBeforeInitalising( GLuint _depthMode )
{
	depthMode = _depthMode;
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setInternalFormatBeforeInitalising( GLuint _internalFormat )
{
	internalFormat = _internalFormat;
}

// ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AFboSurface::setWrapMode( GLuint _wrapMode )
{
	glEnable( GL_TEXTURE_2D );

		glBindTexture(GL_TEXTURE_2D, texID );
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _wrapMode);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _wrapMode);

	glDisable( GL_TEXTURE_2D );
}

